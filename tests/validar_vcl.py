"""Static validation only: no RAD Studio compiler is invoked by this check."""
from pathlib import Path
import re
import xml.etree.ElementTree as ET
root=Path(__file__).resolve().parents[1]
ns={'m':'http://schemas.microsoft.com/developer/msbuild/2003'}
for name in ('Cliente','Servidor'):
    base=root/'vcl'/name
    xml=ET.parse(base/(name+'.cbproj'))
    for tag in ('CppCompile','FormResources','None'):
        for el in xml.findall('.//m:'+tag,ns):
            assert (base/el.attrib['Include'].replace('\\','/')).is_file(),el.attrib
    dfm=(base/f'Unit{name}.dfm').read_text()
    hdr=(base/f'Unit{name}.h').read_text()
    cpp=(base/f'Unit{name}.cpp').read_text()
    for event in re.findall(r'^\s+On\w+ = (\w+)$',dfm,re.M):
        assert re.search(r'\b'+event+r'\s*\(',hdr),event
        assert re.search(r'::'+event+r'\s*\(',cpp),event
    for control,kind in re.findall(r'^  object (\w+): (\w+)$',dfm,re.M):
        assert re.search(r'\b'+kind+r'\s*\*\s*'+control+r'\s*;',hdr),control
    print(f'OK {name}: XML, rutas, componentes y manejadores DFM declarados.')
xml=ET.parse(root/'vcl'/'ChatRatchet.groupproj')
for el in xml.findall('.//m:Projects',ns):
    assert (root/'vcl'/el.attrib['Include'].replace('\\','/')).is_file()
print('OK grupo: archivos referenciados presentes. No sustituye compilacion VCL.')
