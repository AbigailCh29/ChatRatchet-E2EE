#ifndef MOTOR_CHAT_HPP
#define MOTOR_CHAT_HPP
// Win32 anonymous pipes: the VCL executable and the C++ core never share an ABI.
#include <System.hpp>
#include <System.SysUtils.hpp>
#include <Windows.h>
#include <string>
#include <vector>

class Motor {
    HANDLE process_ = NULL, input_ = NULL, output_ = NULL;
    std::string pending_;
    static void closeHandle(HANDLE &h) { if (h) { CloseHandle(h); h = NULL; } }
    static std::wstring quote(const System::UnicodeString &s) {
        std::wstring r = L"\""; unsigned slash = 0;
        for (int i = 1; i <= s.Length(); ++i) {
            wchar_t ch = s[i];
            if (ch == L'\\') { ++slash; continue; }
            if (ch == L'\"') { r.append(2*slash+1, L'\\'); r += ch; }
            else { r.append(slash, L'\\'); r += ch; }
            slash = 0;
        }
        r.append(2*slash, L'\\'); r += L'\"'; return r;
    }
    static void fail(const wchar_t *where, DWORD code) {
        throw System::Sysutils::Exception(System::UnicodeString(where) + L" (Win32 " + System::Sysutils::IntToStr((int)code) + L")");
    }
public:
    Motor() = default;
    Motor(const Motor&) = delete;
    Motor& operator=(const Motor&) = delete;
    ~Motor() { stop(); }
    bool active() const { return process_ != NULL; }
    bool running() const { return process_ && WaitForSingleObject(process_, 0) == WAIT_TIMEOUT; }
    DWORD exitCode() const { DWORD c=0; if(process_) GetExitCodeProcess(process_, &c); return c; }
    void start(const System::UnicodeString &exe, const std::vector<System::UnicodeString> &args) {
        stop(); pending_.clear();
        using namespace System::Sysutils;
        if (!FileExists(exe)) throw Exception(L"Motor no encontrado. Ejecute scripts/preparar_motor.sh o seleccione el EXE.");
        SECURITY_ATTRIBUTES sa = {sizeof(sa), NULL, TRUE};
        HANDLE childRead=NULL, childWrite=NULL;
        auto cleanup = [&](){ closeHandle(childRead); closeHandle(childWrite); closeHandle(input_); closeHandle(output_); };
        if (!CreatePipe(&childRead, &input_, &sa, 16384) || !SetHandleInformation(input_, HANDLE_FLAG_INHERIT, 0) ||
            !CreatePipe(&output_, &childWrite, &sa, 65536) || !SetHandleInformation(output_, HANDLE_FLAG_INHERIT, 0)) {
            DWORD code=GetLastError(); cleanup(); fail(L"No se pudieron abrir tuberias",code);
        }
        std::wstring cmd=quote(exe);
        for (const auto &arg:args) { cmd += L" "; cmd += quote(arg); }
        std::vector<wchar_t> writable(cmd.begin(),cmd.end()); writable.push_back(0);
        STARTUPINFOW si={}; si.cb=sizeof(si); si.dwFlags=STARTF_USESTDHANDLES;
        si.hStdInput=childRead; si.hStdOutput=childWrite; si.hStdError=childWrite;
        PROCESS_INFORMATION pi={};
        auto dir=ExtractFileDir(exe);
        BOOL ok=CreateProcessW(exe.c_str(), writable.data(), NULL,NULL,TRUE,CREATE_NO_WINDOW,NULL,dir.c_str(),&si,&pi);
        DWORD code=ok?0:GetLastError(); closeHandle(childRead); closeHandle(childWrite);
        if (!ok) { cleanup(); fail(L"No se pudo iniciar el motor",code); }
        CloseHandle(pi.hThread); process_=pi.hProcess;
    }
    // Called from VCL's timer; bounded work, no blocking reads.
    std::vector<std::string> poll() {
        std::vector<std::string> lines;
        if (!output_) return lines;
        char buf[4096]; DWORD available=0, got=0; unsigned total=0;
        while(total<65536 && PeekNamedPipe(output_,NULL,0,NULL,&available,NULL) && available) {
            DWORD count=available>sizeof(buf)?sizeof(buf):available;
            if (!ReadFile(output_,buf,count,&got,NULL) || !got) break;
            pending_.append(buf,got); total+=got;
        }
        size_t pos;
        while ((pos=pending_.find('\n'))!=std::string::npos) {
            std::string line=pending_.substr(0,pos); pending_.erase(0,pos+1);
            if(!line.empty() && line.back()=='\r') line.pop_back();
            lines.push_back(line);
        }
        if(!running() && total<65536 && !pending_.empty()) {lines.push_back(pending_);pending_.clear();}
        return lines;
    }
    bool send(const System::UnicodeString &s) {
        if (!running() || !input_ || s.Pos(L"\n") || s.Pos(L"\r")) return false;
        for(int i=1;i<=s.Length();++i) if(s[i]==0) return false;
        System::UTF8String u(s); if(u.Length()>4096) return false;
        std::string line(u.c_str(),u.Length()); line+='\n';
        DWORD n=0; BOOL ok=WriteFile(input_,line.data(),(DWORD)line.size(),&n,NULL);
        SecureZeroMemory(&line[0],line.size()); return ok && n==line.size();
    }
    void closeInput() { closeHandle(input_); }
    void stop() {
        closeInput();
        if (process_) {
            if (WaitForSingleObject(process_,250)==WAIT_TIMEOUT) { TerminateProcess(process_,1); WaitForSingleObject(process_,1000); }
            closeHandle(process_);
        }
        closeHandle(output_); pending_.clear();
    }
};
inline System::UnicodeString utf8Line(const std::string &s) {
    if(s.empty()) return L"";
    int n=MultiByteToWideChar(CP_UTF8,0,s.data(),(int)s.size(),NULL,0);
    if(n<=0) return L"[Texto no UTF-8]";
    std::wstring w(n,L'\0'); MultiByteToWideChar(CP_UTF8,0,s.data(),(int)s.size(),&w[0],n);
    return System::UnicodeString(w.c_str(),n);
}
inline System::UnicodeString findMotor(const System::UnicodeString &name) {
    using namespace System::Sysutils;
    auto dir=ExtractFileDir(ParamStr(0));
    for(int i=0;i<8 && !dir.IsEmpty();++i) {
        auto candidate=IncludeTrailingPathDelimiter(dir)+L"runtime\\"+name;
        if(FileExists(candidate)) return candidate;
        auto parent=ExtractFileDir(dir); if(parent==dir) break; dir=parent;
    }
    return L"";
}
inline bool validPort(const System::UnicodeString &s) {
    if(s.IsEmpty()) return false;
    for(int i=1;i<=s.Length();++i) if(s[i]<L'0'||s[i]>L'9') return false;
    int p=System::Sysutils::StrToIntDef(s,0); return p>=1 && p<=65535;
}
#endif
