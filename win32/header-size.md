# Reducing the size of win32/include/winapi

Measured on 2027-01-02 after fe5775ae (mingw-w64 14.0 headers).
`winapi` has 5,418 KB, or 939 KB compressed (`tar` + `gzip -9`). 1 KB = 1000 bytes.

It had 2,278 KB at 2b60e84d. 01e2f645 (libuv, libevent, curl) added 4.2 MB, most
of it for `shlobj.h` and the COM headers which it includes.

## Done in update-headers.py

| Change | Saves |
|---|---|
| COM inline wrappers (`WIDL_C_INLINE_WRAPPERS`), not used by default | 1,068 KB |
| Version checks for Windows 10, `WINAPI_FAMILY_PARTITION`, `__LP64__`, `_WIN32_WCE`, `_MAC`, `MIDL_PASS` | 92 KB |
| Both together | 1,160 KB (18%), 94 KB compressed |

- With all `ROOTS` included, the output of `tcc -E` has the same tokens and
  macros before and after, for x86_64 and arm64, with and without `UNICODE`,
  `INITGUID`, `COBJMACROS` and `WIN32_LEAN_AND_MEAN`.
- A program which sets an older `_WIN32_WINNT` sees the newer declarations too,
  which may clash with its own fallback definitions.
- 24 version checks remain, as mingw-w64 does not define all the constants.

## Possible, but removes features

For headers, this includes the headers that only they need. The rows overlap.

| Removed | Saves |
|---|---|
| `shlobj.h` (`SHGetFolderPath`, `SHGetKnownFolderPath`; needed by curl etc.) | 1,310 KB |
| `COBJMACROS` macros, for calling COM methods from C | 651 KB |
| `iphlpapi.h` | 459 KB |
| `ntddndis.h`, `windot11.h`: `netioapi.h` needs a patch for a few NDIS types | up to 322 KB |
| `wincrypt.h` (with `ncrypt.h`, `dpapi.h`) | 271 KB |
| `exdisp.h`, `shldisp.h`: drop the includes from `shlguid.h` | 253 KB |
| `msxml.h`: drop the includes from `urlmon.h` and `shobjidl.h` | 209 KB |
| `winioctl.h` | 123 KB |
| `mmsystem.h` | 86 KB |
| `security.h` | 70 KB |
| `*_Proxy` and `*_Stub` declarations | 68 KB |
| `dbghelp.h` | 58 KB |
| `winhttp.h` | 38 KB |
| `winerror.h`: directory service, cluster, IPsec, SxS, log, transaction and DNS codes | 50 KB |

All `ROOTS` still compile without `exdisp.h` and `shldisp.h`, and without
`msxml.h`. No programs were built with them removed.

## Not worth it

- Copyright notices: 36 KB in all files together.
- `sal.h` (16 KB): needed by sample code which uses `_In_` and similar.

## Recommendation

Next, drop `exdisp.h`, `shldisp.h`, `msxml.h` and the `*_Proxy`/`*_Stub`
declarations (about 530 KB), and add the `winerror.h` groups except DNS to `DROP`
(`DnsQuery` callers may use the DNS codes).
