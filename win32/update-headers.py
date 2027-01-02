#!/usr/bin/env python3
"""Update win32/include/winapi and win32/lib/*.def from the mingw-w64 sources.

usage: git clone --depth 1 -b v14.0.0 https://github.com/mingw-w64/mingw-w64
       make cross-x86_64-win32
       win32/update-headers.py mingw-w64

Takes the headers in ROOTS and all they include, without comments, C++ and
code for other processors.  The import lists (LIBS) get the functions declared
in these headers.  COM is left out: shlobj.h and objbase.h are short versions in
win32/include.  Needs 'unifdef' and 'cc'.
"""
import os, re, shutil, subprocess, sys, tempfile

ROOTS = '''winsock2 windows basetyps bcrypt mswsock psapi pshpack1 poppack
    pshpack2 poppack pshpack4 poppack pshpack8 poppack qos restartmanager
    ntsecapi security shellapi tlhelp32 userenv winioctl winsafer ws2tcpip
    wincrypt winsvc mmsystem winhttp dbghelp subauth schannel sddl
    iptypes iphlpapi winperf aclapi shlobj commctrl winnetwk winldap winber winternl pathcch
    ws2bth hvsocket versionhelpers processsnapshot'''.split()

LIBS = '''advapi32 bcrypt gdi32 kernel32 mswsock rstrtmgr secur32 shell32 user32
    userenv version ws2_32 crypt32 dbghelp winhttp winmm iphlpapi psapi ntdll
    ole32 wldap32'''.split()

# in mingw's lists, but not in Windows
MISSING = {'EXPORTS', 'DeviceCapabilitiesExW', 'SetLogonNotifyWindow',
    'Wow64Win32ApiEntry', 'ILLoadFromStream', 'PathProcessCommand',
    'SHRunControlPanel', 'AllocateAndGetTcpExTableFromStack',
    'AllocateAndGetUdpExTableFromStack'}
# in mingw's list of crypt32, but only in advapi32
ADVAPI = {'CryptGetDefaultProviderA', 'CryptGetDefaultProviderW'}

UNIFDEF = '''-D_WIN32 -D_WIN64 -D_IMAGEHLP64 -U__cplusplus
    -U__i386__ -U_X86_ -U__arm__ -U_ARM_ -U__arm64__
    -U__arm64ec__ -U_ARM64EC_ -U__ia64__ -U_IA64_ -U_MSC_VER -U__CYGWIN__
    -U__WIDL__ -URC_INVOKED -UINC_OLE2 -UWIDL_C_INLINE_WRAPPERS
    -U__LP64__ -U_WIN32_WCE -U_MAC -UMIDL_PASS'''.split()

# version checks are resolved for Windows 10, as in _mingw.h
VERSION = '''-k -D_WIN32_WINNT=0x0A00 -DWINVER=0x0A00 -D_WIN32_IE=0x0A00
    -DNTDDI_VERSION=0x0A000010'''.split()

# changes for tcc: file, old text, new text
PATCHES = [
    # fewer headers without WIN32_LEAN_AND_MEAN
    ('windows.h', '#ifndef WIN32_LEAN_AND_MEAN\n', '#ifndef WIN32_LEAN_AND_MEAN\n'
        '#include <mmsystem.h>\n#include <shellapi.h>\n#include <winioctl.h>\n'
        '#ifndef NOCRYPT\n#include <wincrypt.h>\n#endif\n'
        '#endif\n#ifdef __cplusplus\n'),
    ('winnt.h', '#include <psdk_inc/intrin-impl.h>', '#include <intrin.h>'),
    ('winbase.h', '#include <psdk_inc/intrin-impl.h>\n', ''),
    ('winnt.h', '# include <x86intrin.h>\n', ''),
    ('winnt.h', '#include <emmintrin.h>\n', ''),
    # tcc has no 'yield' and no global register variables
    ('winnt.h', 'dmb ishst\\n\\tyield', 'dmb ishst'),
    ('winnt.h', 'register struct _TEB *__mingw_current_teb __asm__("x18");', ''),
    ('winnt.h', 'return __mingw_current_teb;',
        'struct _TEB *t; __asm__("mov %0,x18" : "=r" (t)); return t;'),
    # the same for arm64
    ('winbase.h', '#elif defined (__x86_64__) && !defined (RC_INVOKED)',
        '#elif !defined (RC_INVOKED)'),
    # no COM
    ('accctrl.h', '#include <wtypes.h>\n', ''),
    ('naptypes.h', '#include <ole2.h>\n', ''),
    ('naptypes.h', '#include <oaidl.h>\n', ''),
    ('naptypes.h', '#include <ocidl.h>\n', ''),
    # avoid large headers
    ('windows.h', '#include <winnetwk.h>\n', ''),
    ('windows.h', '#include <virtdisk.h>\n', ''),
    ('winsafer.h', '#include <wincrypt.h>\n', 'typedef unsigned int ALG_ID;\n'),
    ('userenv.h', '#include <wbemcli.h>\n', ''),
    ('userenv.h', 'IWbemServices', 'void'),
    ('userenv.h', 'IWbemClassObject', 'void'),
    ('userenv.h', 'SAFEARRAY', 'void'),
]

# constants for other processors, and error codes of special areas
DROP = re.compile(r'#define (?:IMAGE_REL_(?!AMD64|I386|BASED)|EMARCH_|'
    r'(?:CERTSRV|COMADMIN|COMQC|D2DERR|D3D\w*|DWRITE|DXGI|FWP|MSSIPOTF|NAP|OSS|'
    r'SCARD|SCHED|SPAPI|TBS|WINCODEC|XACT|XENROLL)_\w+ +_\w+_TYPEDEF_|'
    r'ERROR_(?:DS|CLUSTER|IPSEC|SXS|LOG(?!_FILE_FULL)|TRANSACTION(?:AL)?)_).*\n')

def strip(s):
    """remove comments, blank lines and indentation, but keep the copyright notice"""
    s = s.replace('\r', '')
    notice = re.match(r'\s*(/\*.*?\*/\n)?', s, re.S).group(1) or ''
    s = re.sub(r'("(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\')|/\*.*?\*/|//[^\n]*',
               lambda m: m.group(1) or ' ', s[len(notice):], flags=re.S)
    s = re.sub(r'(?<=\S)[ \t]{2,}', ' ', s)
    s = re.sub(r'__MSABI_LONG\((\w+)\)', r'\1L', s)
    s = re.sub(r'\s*\n\s*', '\n', s).lstrip()
    return notice + DROP.sub('', s)

win32 = os.path.dirname(os.path.abspath(__file__))
headers = os.path.join(sys.argv[1], 'mingw-w64-headers')
winapi = os.path.join(win32, 'include', 'winapi')
tmp = os.path.realpath(tempfile.mkdtemp())

for d in 'crt', 'include', 'include/psdk_inc':
    out = os.path.join(tmp, 'psdk_inc' if 'psdk' in d else '')
    os.makedirs(out, exist_ok=True)
    for f in os.listdir(os.path.join(headers, d)):
        # the C runtime headers are not taken from mingw
        if f.endswith('.h') and (d != 'crt' or f in
                ('_bsd_types.h', '_mingw_unicode.h', '_timeval.h')):
            shutil.copy(os.path.join(headers, d, f), out)
# netioapi.h needs only two types of the large ntddndis.h
s = open(tmp + '/ntddndis.h', encoding='latin1').read()
PATCHES.append(('netioapi.h', '#include <ntddndis.h>\n', ''.join(re.findall(
    r'typedef enum _NDIS_(?:PHYSICAL_)?MEDIUM \{[^}]*\}[^;]*;\n', s))
    + '#define NDIS_IF_MAX_STRING_SIZE IF_MAX_STRING_SIZE\n'))
for f, old, new in PATCHES:
    f = os.path.join(tmp, f)
    s = open(f, encoding='latin1', newline='').read().replace('\r', '')
    assert old in s, (f, old)
    open(f, 'w', encoding='latin1').write(s.replace(old, new))

s = open(tmp + '/sdkddkver.h').read()
values = dict(re.findall(
    r'#define ((?:_WIN32_WINNT_|_WIN32_IE_|NTDDI_(?!VERSION))\w+) (\w+)', s))
VERSION += ['-D%s=%s' % (n, values.get(v, v)) for n, v in values.items()]

# let tcc list the needed files
r = subprocess.run([win32 + '/../x86_64-win32-tcc', '-vv', '-c', '-', '-o',
    tmp + '/out.o', '-nostdinc',
    '-DSECURITY_WIN32', '-I' + win32 + '/../include',
    '-I' + win32 + '/include', '-I' + tmp], text=True, capture_output=True,
    input=''.join('#include <%s.h>\n' % h for h in ROOTS))
if r.returncode:
    sys.exit(r.stderr)
shutil.rmtree(winapi)
words = set()
for f in sorted(set(re.findall(r'[-=]> *(%s/.*\.h)' % re.escape(tmp), r.stdout))):
    out = os.path.join(winapi, os.path.relpath(f, tmp))
    os.makedirs(os.path.dirname(out), exist_ok=True)
    flags = UNIFDEF
    s = open(f, encoding='latin1').read()
    if not f.endswith(('sdkddkver.h', 'winapifamily.h')):
        flags = UNIFDEF + VERSION
        s = re.sub(r'(?<!define )WINAPI_FAMILY_PARTITION *\((\([^()]*\)|[^()])*\)', '1', s)
    s = strip(subprocess.run(['unifdef'] + flags, input=s, text=True,
        encoding='latin1', capture_output=True).stdout)
    open(out, 'w', encoding='latin1', newline='').write(s)
    words.update(re.findall(r'\w+', s))
shutil.rmtree(tmp)

for lib in LIBS:
    crt = os.path.join(sys.argv[1], 'mingw-w64-crt')
    f = os.path.join(crt, 'lib-common', lib + '.def')
    s = subprocess.run(['cc', '-E', '-P', '-w', '-xc', '-DDEF_X64',
        '-I' + crt + '/def-include', f if os.path.exists(f) else f + '.in'],
        text=True, capture_output=True, check=True).stdout
    names = set(re.findall(r'(?m)^(\w+)(?:@\d+)?\s*$', s))
    f = os.path.join(win32, 'lib', lib + '.def')
    if os.path.exists(f):
        words.update(open(f).read().split())
    open(f, 'w').write('LIBRARY %s.dll\n\nEXPORTS\n%s\n' % (lib,
        '\n'.join(sorted(names & words - MISSING
            - (ADVAPI if lib == 'crypt32' else set()), key=str.lower))))
