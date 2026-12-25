from pathlib import Path
import subprocess as sp
import struct
def run(*args):sp.run(args,check=True)
def out(*args):return sp.check_output(args,text=True)
dlls={
'kernel32.dll':'GetModuleHandleW ExitProcess GetTickCount64 GetLocalTime GetEnvironmentVariableW CreateDirectoryW GetPrivateProfileIntW WritePrivateProfileStringW CreateMutexW GetLastError SetLastError Sleep GetCurrentProcessId CreateThread CloseHandle LoadLibraryW GetProcAddress FreeLibrary GetFileAttributesW CreateFileW WriteFile MoveFileW DeleteFileW',
'user32.dll':'RegisterClassExW CreateWindowExW DefWindowProcW ShowWindow ShowWindowAsync SendMessageTimeoutW GetMessageW TranslateMessage DispatchMessageW PostQuitMessage LoadCursorW GetSystemMetrics SetTimer KillTimer GetCursorPos GetWindowRect SetCapture ReleaseCapture SetWindowPos DestroyWindow GetDC ReleaseDC UpdateLayeredWindow CreatePopupMenu AppendMenuW ModifyMenuW TrackPopupMenu DestroyMenu SetForegroundWindow SetFocus SendMessageW IsDialogMessageW MessageBoxW SetCursor GetDoubleClickTime GetSysColorBrush FindWindowW LoadIconW PostMessageW EnableWindow SetWindowTextW GetForegroundWindow GetWindowThreadProcessId GetClassNameW IsIconic GetWindowLongW SetWindowLongW GetLastInputInfo RegisterWindowMessageW MonitorFromWindow GetMonitorInfoW',
'gdi32.dll':'CreateCompatibleDC CreateDIBSection SelectObject DeleteObject DeleteDC GetStockObject CreateFontW SetTextColor SetBkMode',
'shell32.dll':'ShellExecuteW SHGetKnownFolderPath Shell_NotifyIconW',
'ole32.dll':'CoTaskMemFree',
'bcrypt.dll':'BCryptOpenAlgorithmProvider BCryptGetProperty BCryptCreateHash BCryptHashData BCryptFinishHash BCryptDestroyHash BCryptCloseAlgorithmProvider',
'winhttp.dll':'WinHttpOpen WinHttpConnect WinHttpOpenRequest WinHttpSetTimeouts WinHttpSendRequest WinHttpReceiveResponse WinHttpQueryHeaders WinHttpReadData WinHttpCloseHandle'}
asm=['.section .idata,"aw",@progbits']
for i,d in enumerate(dlls):asm+=[f'.long ilt{i}-0x400000,0,0,dll{i}-0x400000,iat{i}-0x400000']
asm+=['.zero 20','.balign 8']
for i,v in enumerate(dlls.values()):asm+=[f'ilt{i}:']+[f'.quad hint_{f}-0x400000' for f in v.split()]+['.quad 0']
for i,v in enumerate(dlls.values()):
 asm+=[f'iat{i}:']
 for f in v.split():asm += [f'.global p_{f}',f'p_{f}:',f'.quad hint_{f}-0x400000']
 asm+=['.quad 0']
for i,(d,v) in enumerate(dlls.items()):
 asm += [f'dll{i}:',f'.asciz "{d}"']
 for f in v.split():asm+=['.balign 2',f'hint_{f}:','.short 0',f'.asciz "{f}"']
asm+=['.section .rodata,"a",@progbits','.balign 8','.global hdOrbit','hdOrbit:','.incbin "orbit_hd.bin"','.balign 8','.global plushData','plushData:','.incbin "plush.bin"']
Path('imports.s').write_text('\n'.join(asm)+'\n')
Path('layout.ld').write_text('''ENTRY(entry)
SECTIONS {
 . = 0x401000; .text : { *(.text*) *(.rodata*) }
 . = ALIGN(4096); _dataaddr = .; .data : { *(.data*) *(.bss*) *(COMMON) BYTE(0) }
 . = ALIGN(4096) + 0x1000; _idataaddr = .; .idata : { *(.idata*) }
 /DISCARD/ : { *(.eh_frame*) *(.comment*) *(.note*) *(.got*) }
}
''')
run('gcc','-c','imports.s','-o','imports.o');run('ld','-T','layout.ld','-o','desk.elf','desk.o','imports.o')
symbols={x.split()[2]:int(x.split()[0],16) for x in out('nm','desk.elf').splitlines() if len(x.split())==3}
for s in ('text','data','idata'):
 run('objcopy','-O','binary','--only-section=.'+s,'desk.elf',s+'.bin')
 target='.idata$2' if s=='idata' else '.'+s
 flags='alloc,load,readonly,code,contents' if s=='text' else 'alloc,load,data,contents'
 run('objcopy','-I','binary','-O','pe-x86-64','--binary-architecture=i386:x86-64','--rename-section','.data='+target+','+flags,s+'.bin',s+'.coff.o')
# Embed a standard Common Controls v6 manifest for TaskDialog.
manifest=b"""<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<assembly xmlns="urn:schemas-microsoft-com:asm.v1" xmlns:asmv3="urn:schemas-microsoft-com:asm.v3" manifestVersion="1.0">
<assemblyIdentity version="1.0.0.0" processorArchitecture="amd64" name="BloubPet.Desktop" type="win32"/>
<dependency><dependentAssembly><assemblyIdentity type="win32" name="Microsoft.Windows.Common-Controls" version="6.0.0.0" processorArchitecture="*" publicKeyToken="6595b64144ccf1df" language="*"/></dependentAssembly></dependency>
<asmv3:application><asmv3:windowsSettings>
<dpiAware xmlns="http://schemas.microsoft.com/SMI/2005/WindowsSettings">true/pm</dpiAware>
<dpiAwareness xmlns="http://schemas.microsoft.com/SMI/2016/WindowsSettings">PerMonitorV2, PerMonitor</dpiAwareness>
</asmv3:windowsSettings></asmv3:application>
</assembly>"""
rsrcaddr=(symbols['_idataaddr']+Path('idata.bin').stat().st_size+4095)&~4095
rsrcrva=rsrcaddr-0x400000
# Convert the multi-resolution ICO into Windows RT_ICON and RT_GROUP_ICON resources.
ico=Path('assets/BloubPet.ico').read_bytes()
reserved,kind,count=struct.unpack_from('<HHH',ico)
assert reserved==0 and kind==1 and count>=6
icons={}
group=bytearray(struct.pack('<HHH',0,1,count))
for i in range(count):
    width,height,colors,reserved,planes,depth,length,offset=struct.unpack_from('<BBBBHHII',ico,6+i*16)
    assert offset+length<=len(ico) and length>0
    iconid=i+1
    icons[iconid]={1033:ico[offset:offset+length]}
    group+=struct.pack('<BBBBHHIH',width,height,colors,0,planes or 1,depth or 32,length,iconid)
tree={3:icons,14:{101:{1033:bytes(group)}},24:{1:{1033:manifest}}}
resource=bytearray();leaves=[]
def alloc(n):
    pos=len(resource);resource.extend(bytes(n));return pos
def directory(node):
    pos=alloc(16+8*len(node))
    struct.pack_into('<IIHHHH',resource,pos,0,0,0,0,0,len(node))
    for i,(ident,value) in enumerate(sorted(node.items())):
        if isinstance(value,dict):target=directory(value)|0x80000000
        else:target=alloc(16);leaves.append((target,value))
        struct.pack_into('<II',resource,pos+16+i*8,ident,target)
    return pos
assert directory(tree)==0
for pos,value in leaves:
    while len(resource)%4:resource.append(0)
    start=len(resource);resource.extend(value)
    struct.pack_into('<IIII',resource,pos,rsrcrva+start,len(value),0,0)
resource=bytes(resource)
Path('manifest.bin').write_bytes(resource)
run('objcopy','-I','binary','-O','pe-x86-64','--binary-architecture=i386:x86-64','--rename-section','.data=.rsrc,alloc,load,readonly,data,contents','manifest.bin','manifest.coff.o')
run('ld','-mi386pep' ,'--image-base','0x400000','--subsystem','windows','--major-os-version','6','--major-subsystem-version','6','--disable-dynamicbase','--disable-high-entropy-va','--nxcompat','--entry',hex(symbols['entry']),'--section-start','.text=0x401000','--section-start','.data='+hex(symbols['_dataaddr']),'--section-start','.idata='+hex(symbols['_idataaddr']),'--section-start','.rsrc='+hex(rsrcaddr),'-o','BloubPet.exe','text.coff.o','data.coff.o','idata.coff.o','manifest.coff.o')
for s in ('text','data','idata'):
 run('objcopy','-O','binary','--only-section=.'+s,'BloubPet.exe','check-'+s+'.bin')
 assert Path('check-'+s+'.bin').read_bytes().startswith(Path(s+'.bin').read_bytes()),s
run('objcopy','-O','binary','--only-section=.rsrc','BloubPet.exe','check-rsrc.bin')
assert Path('check-rsrc.bin').read_bytes().startswith(resource)
print('PASS: linked Windows PE code, atlas and imports at resolved RVAs',Path('BloubPet.exe').stat().st_size)
