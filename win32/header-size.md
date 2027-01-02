# Reducing the size of win32/include/winapi

Measured on 2027-01-02 with the mingw-w64 14.0 headers.
`winapi` has 3,243 KB, or 644 KB compressed (`tar` + `gzip -9`). 1 KB = 1000 bytes.

## Done

| Change | Saves |
|---|---|
| COM and OLE headers, and the shell, MSXML and Internet Explorer interfaces | 2,174 KB |
| COM inline wrappers (`WIDL_C_INLINE_WRAPPERS`), not used by default | 1,068 KB |
| Version checks for Windows 10, `WINAPI_FAMILY_PARTITION`, `__LP64__`, `_WIN32_WCE`, `_MAC`, `MIDL_PASS` | 92 KB |

- COM: `shlobj.h` and `objbase.h` in `win32/include` are short versions, written by
  hand, and `ole32.def` has only the functions in `objbase.h`. libuv and libevent
  compile to the same code as with the full headers.
- A program which sets an older `_WIN32_WINNT` sees the newer declarations too,
  which may clash with its own fallback definitions.
- Some version checks remain, as mingw-w64 does not define all the constants.

## Possible, but removes features

For headers, this includes the headers that only they need.

| Removed | Saves |
|---|---|
| `iphlpapi.h` | 580 KB |
| `ntddndis.h` | 322 KB |
| `wincrypt.h` | 271 KB |
| `commctrl.h` | 180 KB |
| `winioctl.h` | 123 KB |
| `mmsystem.h` | 86 KB |
| `security.h` | 70 KB |
| `dbghelp.h` | 58 KB |
| `winldap.h` | 45 KB |
| `winhttp.h` | 38 KB |
| `winerror.h`: directory service, cluster, IPsec, SxS, log, transaction and DNS codes | 50 KB |

`netioapi.h` needs a patch for a few NDIS types when `ntddndis.h` is removed.

## Not worth it

- Copyright notices: 33 KB in all files together.
- `sal.h` (16 KB): needed by sample code which uses `_In_` and similar.

## Recommendation

Next, add the `winerror.h` groups except DNS to `DROP` (`DnsQuery` callers may use
the DNS codes), and patch `netioapi.h` to do without `ntddndis.h`.
