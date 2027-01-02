/* ucrtbase.dll has no debug heap: as in the release version of MSVC's
   header, the report functions do nothing */
#ifndef _INC_CRTDBG
#define _INC_CRTDBG

#define _CRT_WARN 0
#define _CRT_ERROR 1
#define _CRT_ASSERT 2
#define _CRTDBG_MODE_FILE 1
#define _CRTDBG_MODE_DEBUG 2
typedef void *_HFILE;
#define _CrtSetReportMode(type, mode) 0
#define _CrtSetReportFile(type, file) ((_HFILE)0)

#endif
