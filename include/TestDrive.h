//================================================================================
// Copyright (c) 2013 ~ 2023. HyungKi Jeong(clonextop@gmail.com)
// Freely available under the terms of the 3-Clause BSD License
// (https://opensource.org/licenses/BSD-3-Clause)
// 
// Redistribution and use in source and binary forms,
// with or without modification, are permitted provided
// that the following conditions are met:
// 
// 1. Redistributions of source code must retain the above copyright notice,
//    this list of conditions and the following disclaimer.
// 
// 2. Redistributions in binary form must reproduce the above copyright notice,
//    this list of conditions and the following disclaimer in the documentation
//    and/or other materials provided with the distribution.
// 
// 3. Neither the name of the copyright holder nor the names of its contributors
//    may be used to endorse or promote products derived from this software
//    without specific prior written permission.
// 
// THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
// AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
// THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
// PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS
// BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
// CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE
// GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
// HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT,
// STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
// ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY
// OF SUCH DAMAGE.
// 
// Title : TestDrive system
// Rev.  : 4/12/2023 Wed (clonextop@gmail.com)
//================================================================================
#ifndef __TESTDRIVE_H__
#define __TESTDRIVE_H__
#include "TestDriveVersion.h"
#include "UtilFramework.h"

#define	REDIRECT_ARGUMENT(n)			(0xFEED0000|(n))

#ifdef __cplusplus
extern "C" {
#endif

/*
// Semaphore
interface ITDSemaphore{
	STDMETHOD_(int, Down)(void) PURE;
	STDMETHOD_(int, Up)(void) PURE;
	STDMETHOD_(void, Release)(void) PURE;
};
*/

typedef enum {
	COLORTYPE_ALPHA,			// A8
	COLORTYPE_LUMINANCE,		// L8
	COLORTYPE_LUMINANCE_ALPHA,	// L8A8
	COLORTYPE_RGB_565,			// R5G6B5
	COLORTYPE_RGBA_4444,		// R4G4B4A4
	COLORTYPE_RGBA_5551,		// R5G5B5A1
	COLORTYPE_RGB_888,			// R8G8B8
	COLORTYPE_ABGR_8888,		// A8B8G8R8
	COLORTYPE_RGBA_8888,		// R8G8B8A8
	COLORTYPE_ARGB_8888,		// A8R8G8B8
	COLORTYPE_SIZE
} COLORFORMAT;

/*
typedef enum{
	HTML_BY_ID,
	HTML_BY_NAME,
	HTML_BY_TAG,
}HTML_ENUM;
*/

/*
interface ITDHtml{
	STDMETHOD_(ITDObject*, GetObject)(void) PURE;					// get common interface object
	STDMETHOD_(void, SetManager)(ITDHtmlManager* pManager, DWORD dwID = 0) PURE;		// set control manager 
	STDMETHOD_(void, Navigate)(LPCTSTR lpszURL, LPCTSTR lpszTargetFrame = NULL) PURE;	// navigate
	STDMETHOD_(BOOL, CallJScript)(LPCTSTR lpszScript, ...) PURE;	// call Java script
	STDMETHOD_(int, GetWidth)(void) PURE;							// get page width
	STDMETHOD_(int, GetHeight)(void) PURE;							// get page height
	STDMETHOD_(void, SetBlockNewWindow)(BOOL bBlock = TRUE) PURE;	// blocking new window
	STDMETHOD_(BOOL, PutText)(LPCTSTR lpszName, LPCTSTR lpszObjectID, LPCTSTR lpszText) PURE;	// set text in the form window
	STDMETHOD_(BOOL, GetText)(LPCTSTR lpszName, LPCTSTR lpszObjectID, LPTSTR lpszText, DWORD dwSize) PURE;	// get text in the form window
	STDMETHOD_(BOOL, ClickButton)(LPCTSTR lpszText) PURE;			// click the button in the form window
};

// E-Mail interface
interface ITDMail{
	STDMETHOD_(void, SetSender)(LPCTSTR lpszAddress, LPCTSTR lpszName = NULL) PURE;		// sender's mail address and name
	STDMETHOD_(void, AddRecipient)(LPCTSTR lpszAddress, LPCTSTR lpszName = NULL) PURE;	// recipient's mail address and name
	STDMETHOD_(void, SetSubject)(LPCTSTR lpszSubject) PURE;	// mail title
	STDMETHOD_(void, AddText)(LPCTSTR lpszText) PURE;		// add text of mail body
	STDMETHOD_(void, AddFile)(LPCTSTR lpszFileName) PURE;	// add file
	STDMETHOD_(BOOL, Send)(void) PURE;						// send email operation
	STDMETHOD_(void, Release)(void) PURE;					// release this object : make sure to call this in the end of process
};
*/

//---------------------------------------------------------------------------
/*
interface ITDDocument;
class ITDImplSystem;
*/
typedef struct{
	uint64_t		dwMemorySize;
	uint32_t		UserConfig[1022];
}TESTDRIVE_CONFIG;

// System memory interface
interface ITDMemory {
	virtual bool Create(uint64_t dwByteSize, const char* sName = NULL) = 0;	// create system memory with size
	virtual void Release(void) = 0;							// delete system memory
	virtual bool IsInitialized(void) = 0;						// is system memory existed?
	virtual uint64_t Size(void) = 0;						// get memory byte size
	virtual bool IsValidAddress(uint64_t dwAddress) = 0;		// get address validation
	virtual uint8_t* GetPointer(uint64_t dwAddress = 0, uint64_t dwSize = 0) = 0;		// get pointer from address and size definition
	virtual bool LoadFile(const char* sFileName, uint64_t offset) = 0;	// set memory from description file
	virtual bool SaveFile(const char* sFileName, uint64_t offset, uint64_t size, bool bCompress = true) = 0;	// save memory to file
	virtual bool LoadImage(const char* sFileName, uint64_t dwOffset, COLORFORMAT iColorType, uint32_t stride = 0) = 0;	// load memory from image file
	virtual bool StoreImage(const char* sFileName, uint64_t dwOffset,  uint32_t dwWidth, uint32_t dwHeight, COLORFORMAT iColorType, bool bStoreAlpha = FALSE, uint32_t stride = 0) = 0;	// save memory to image file
	virtual TESTDRIVE_CONFIG* GetConfig(void) = 0;
	virtual const char* Name(void) = 0;
};

/*

typedef enum{
	SPEAK_DEFAULT			= 0,
	SPEAK_ASYNC				= 1L << 0,
	SPEAK_PURGEBEFORESPEAK	= 1L << 1,
	SPEAK_IS_FILENAME		= 1L << 2,
	SPEAK_IS_XML			= 1L << 3,
	SPEAK_IS_NOT_XML		= 1L << 4,
	SPEAK_PERSIST_XML		= 1L << 5,
	SPEAK_NLP_SPEAK_PUNC	= 1L << 6,
	SPEAK_NLP_MASK			= SPEAK_NLP_SPEAK_PUNC,
	SPEAK_VOICE_MASK		= SPEAK_ASYNC | SPEAK_PURGEBEFORESPEAK | SPEAK_IS_FILENAME | SPEAK_IS_XML | SPEAK_IS_NOT_XML | SPEAK_NLP_MASK | SPEAK_PERSIST_XML,
	SPEAK_UNUSED_FLAGS		= ~SPEAK_VOICE_MASK
} 	SPEAK_MODE;

typedef const char* (*TD_REDIRECT_LOG)(LPCTSTR lpszLog, int iID);
typedef BOOL (*SEARCH_FILE_FUNCTION)(LPCTSTR sPath, LPVOID pData);

typedef enum{
	TD_INTERFACE_MAIL,
	TD_INTERFACE_MOVIE,
	TD_INTERFACE_SERIAL,
}TD_INTERFACE;

// TestDrive system interface
interface ITDSystem{
	typedef enum {
		TITLE_MAIN,
		TITLE_WORK,
		TITLE_DOC,
		TITLE_MAX
	} TITLE_ID;

	typedef enum {
		PROFILE_ID_INITIALIZE,
		PROFILE_ID_CHECK,
		PROFILE_ID_CLEANUP,
		PROFILE_ID_SW_COMPILE,
		PROFILE_ID_HW_COMPILE,
	} PROFILE_ID;

	typedef enum {
		SYSMSG_INFO,
		SYSMSG_WARNING,
		SYSMSG_ERROR,
		SYSMSG_NONE	= -1,
	} SYSMSG_ID;

	STDMETHOD_(DWORD, GetVersion)(void) PURE;											// get testdrive version. it must be equal to 'TESTDRIVE_VERSION'
	STDMETHOD_(DWORD, GetLocale)(void) PURE;											// get current locale .ex) LANG_KOREAN, LANG_JAPANESE, LANG_ENGLISH
	STDMETHOD_(void, SetTitle)(TITLE_ID id, LPCTSTR szTitle) PURE;						// set windows title (MAIN/WORK/DOCUMENT)
	STDMETHOD_(void, SetProfile)(PROFILE_ID id, LPCTSTR lpszFileName) PURE;				// set default profile slot. (If lpszFileName is NULL, id's profile slot will be removed.)
	STDMETHOD_(void, ClearLog)(void) PURE;												// clear log output message windows
	STDMETHOD_(void, LogOut)(LPCTSTR szMsg, SYSMSG_ID id = SYSMSG_INFO) PURE;			// put the log message to the output window
	STDMETHOD_(void, LogInfo)(LPCTSTR szFormat, ...) PURE;								// put info log message to the output window
	STDMETHOD_(void, LogWarning)(LPCTSTR szFormat, ...) PURE;							// put warning log message to the output window
	STDMETHOD_(void, LogError)(LPCTSTR szFormat, ...) PURE;								// put error log message to the output window
	STDMETHOD_(BOOL, RunProfile)(LPCTSTR szFileName, BOOL bSystem = FALSE) PURE;		// run *.profile/sp file
	STDMETHOD_(int, ExecuteFile)(LPCTSTR lpszFileName, LPCTSTR lpszArg, BOOL bSystemLog, TD_REDIRECT_LOG func, LPCTSTR lpszWorkDir, ...) PURE;	// run *.exe/com/bat file
	STDMETHOD_(ITDImplSystem*, GetImplementation)(void) PURE;							// get current system application implementation
	STDMETHOD_(ITDDocument*, GetDocument)(LPCTSTR lpszName) PURE;						// get document named as 'lpszName'
	STDMETHOD_(ITDMemory*, GetMemory)(LPCTSTR lpszName = NULL, BOOL bForced = FALSE) PURE;		// get system memory named as 'lpszName', if(lpszName == NULL) get first system memory, if(can't find memory && bForced) return new memory
	STDMETHOD_(double, GetElapsedTime)(LONGLONG& llPrevTime) PURE;						// get elapsed time from llPrevTime
	STDMETHOD_(ITDMail*, CreateMail)(void) PURE;										// create e-mail interface : must call ITDMail::Release when process is terminated
	STDMETHOD_(ITDMovie*, CreateMovieInterface)(void) PURE;								// create movie generator interface : must call ITDMovie::Release when process is terminated
	STDMETHOD_(ITDSerialCom*, CreateSerialComInterface)(void) PURE;						// create serial communication interface : must call ITDSerialCom::Release when process is terminated
	STDMETHOD_(PVOID, CreateInterface)(TD_INTERFACE td_inf) PURE;						// create extended interface

	STDMETHOD_(BOOL, VerilatorCompile)(LPCTSTR lpszFileName, LPCTSTR lpszWorkDir, LPCTSTR lpszOption = NULL) PURE;	// using verilator compiler : default option = "-sv -cc --compiler msvc"
	STDMETHOD_(BOOL, GTKWave)(LPCTSTR lpszCommandLine, LPCTSTR lpszWorkDir = NULL) PURE;// use gtkwave
	STDMETHOD_(BOOL, CppCheck)(LPCTSTR lpszPath, LPCTSTR lpszArgs = NULL) PURE;			// CppCheck
	STDMETHOD_(void, PeekAndPumpMessage)(void) PURE;									// pump message function for long-term execution
	STDMETHOD_(LPCTSTR, GetProjectPath)(void) PURE;										// get current project path
	STDMETHOD_(void, Speak)(LPCTSTR msg, DWORD flags = SPEAK_DEFAULT) PURE;				// TTS speaking
	STDMETHOD_(ITDSemaphore*, CreateSemaphore)(int iInitValue = 1) PURE;				// must be release
	STDMETHOD_(void, SendCommand)(ITDDocument* pDoc, DWORD command, WPARAM wParam = NULL, LPARAM lParam = NULL) PURE;	// must be release
	STDMETHOD_(void, SetForeground)(void) PURE;											// set testdrive program to foreground window
	STDMETHOD_(LPCTSTR, RetrieveFullPath)(LPCTSTR szPath = NULL) PURE;					// change szPath to full path name
	STDMETHOD_(void, TryQuit)(void) PURE;												// try to exit testdrive program
	STDMETHOD_(BOOL, InsertCodeInception)(LPCTSTR lpszTargetFile, LPCTSTR lpszInceptionFile, LPCTSTR lpszTitle = NULL, LPCTSTR lpszAuthor = NULL, LPCTSTR lpszVersion = NULL) PURE;	// insert code inception to source file
	STDMETHOD_(BOOL, ReplaceText)(LPCTSTR lpszTargetFile, LPCTSTR lpszReplaceDescFile) PURE;	// replace strings with replace files
	STDMETHOD_(BOOL, SearchSubPathFile)(LPCTSTR sSearchPath, LPCTSTR sFileName, SEARCH_FILE_FUNCTION SearchFunc, LPVOID pData) PURE;	// search sub-tree path

	STDMETHOD_(int, GetConfigInt)(LPCTSTR sKey, int iDefault = 0) PURE;
	STDMETHOD_(void, SetConfigInt)(LPCTSTR sKey, int iData) PURE;
	STDMETHOD_(LPCTSTR, GetConfigString)(LPCTSTR sKey) PURE;
	STDMETHOD_(void, SetConfigString)(LPCTSTR sKey, LPCTSTR sData) PURE;
};

// Document level implementation template
interface ITDImplDocument{
	STDMETHOD_(BOOL, OnCommand)(DWORD command, WPARAM wParam = NULL, LPARAM lParam = NULL) PURE;	// command input from system application or other documentations
	STDMETHOD_(void, OnViewUpdate)(ITDBuffer* pBuffer) PURE;	// from buffer controls
	STDMETHOD_(BOOL, OnPropertyUpdate)(ITDPropertyData* pProperty) PURE;	// from properties window
	STDMETHOD_(void, OnSize)(int width, int height) PURE;		// view window size change
	STDMETHOD_(void, OnShow)(BOOL bShow) PURE;					// show window
	STDMETHOD_(void, Release)(void) PURE;						// release this object
};

class TDImplDocumentBase : public ITDImplDocument{
public:
	TDImplDocumentBase(void){}
	virtual ~TDImplDocumentBase(void){};

	STDMETHOD_(BOOL, OnCommand)(DWORD command, WPARAM wParam = NULL, LPARAM lParam = NULL) {return FALSE;};
	STDMETHOD_(void, OnViewUpdate)(ITDBuffer* pBuffer) {};
	STDMETHOD_(BOOL, OnPropertyUpdate)(ITDPropertyData* pProperty){return FALSE;};
	STDMETHOD_(void, OnSize)(int width, int height) {};
	STDMETHOD_(void, OnShow)(BOOL bShow) {};
	STDMETHOD_(void, Release)(void) {delete this;}
};

#define		TD_EXTERNAL_COMMAND		((DWORD)-1)				// SendMessage(WM_USER,--) from external, it represent on ITDImplDocument::OnCommand(EXTERNAL_COMMAND,--)


// Document level interface
interface ITDDocument{
	STDMETHOD_(LPCTSTR, DocumentTitle)(LPCTSTR lpszTitle = NULL) PURE;	// get/set current document name
	STDMETHOD_(ITDImplDocument*, GetImplementation)(void) PURE;	// get system application implementation
	STDMETHOD_(ITDSystem*, GetSystem)(void) PURE;				// get system control interface

	STDMETHOD_(ITDBuffer*, GetBuffer)(LPCTSTR lpszName) PURE;	// get buffer object
	STDMETHOD_(ITDReport*, GetReport)(LPCTSTR lpszName) PURE;	// get report object
	STDMETHOD_(ITDChart*, GetChart)(LPCTSTR lpszName) PURE;		// get chart object
	STDMETHOD_(ITDButton*, GetButton)(LPCTSTR lpszName) PURE;	// get button object
	STDMETHOD_(ITDHtml*, GetHtml)(LPCTSTR lpszName) PURE;	// get button object
	STDMETHOD_(ITDBuffer*, CreateBuffer)(LPCTSTR lpszName, int x, int y, int width, int height) PURE;		// create buffer object
	STDMETHOD_(ITDReport*, CreateReport)(LPCTSTR lpszName, int x, int y, int width, int height) PURE;		// create report object
	STDMETHOD_(ITDButton*, CreateButton)(LPCTSTR lpszName, int x, int y, int width, int height) PURE;		// create button object
	STDMETHOD_(ITDHtml*, CreateHtml)(LPCTSTR lpszName, int x, int y, int width, int height, BOOL bWebView2 = FALSE) PURE;			// create HTML object

	STDMETHOD_(void, Lock)(void) PURE;		// lock this document and reference count++
	STDMETHOD_(void, UnLock)(void) PURE;	// unlock this document and reference count--
	STDMETHOD_(BOOL, IsLocked)(void) PURE;	// Is reference count zero?
	STDMETHOD_(void, SetAutoClose)(BOOL bClose = TRUE) PURE;	// auto close when reference count is zero
	STDMETHOD_(void, SetDescription)(LPCTSTR lpszDesc) PURE;	// set document description
	STDMETHOD_(int, GetConfigInt)(LPCTSTR lpszKeyName, int iDefaultValue = 0) PURE;	// get integer value from configuration file
	STDMETHOD_(void, SetConfigInt)(LPCTSTR lpszKeyName, int iSetValue) PURE;		// set integer value from configuration file
	STDMETHOD_(void, GetConfigString)(LPCTSTR lpszKeyName, LPTSTR lpszStr, DWORD dwSize, LPCTSTR lpszDefault = _T("")) PURE;	// get string from configuration file
	STDMETHOD_(void, SetConfigString)(LPCTSTR lpszKeyName, LPCTSTR lpszStr) PURE;	// set string from configuration file

	STDMETHOD_(void, ClearAllProperty)(void) PURE;	// clear all property data
	STDMETHOD_(ITDPropertyData*, AddPropertyData)(PROPERTY_TYPE Type, DWORD iID, LPCTSTR lpszName, DWORD_PTR pData, LPCTSTR lpszDesc = NULL) PURE;	// add new property data

	STDMETHOD_(void, SetTimer)(UINT nIDEvent, UINT nElapse) PURE;	// set time event, and it will call the ITDImplDocument::OnCommand
	STDMETHOD_(void, KillTimer)(UINT nIDEvent) PURE;				// kill timer event

	STDMETHOD_(HWND, GetWindowHandle)(void) PURE;				// get document window handle
	STDMETHOD_(void, SetForegroundDocument)(void) PURE;			// set foreground document
	STDMETHOD_(void, AddWatchDogPath)(LPCTSTR lpszPath, DWORD dwID = 0, BOOL bSearchSubDir = FALSE) PURE;	// add watch-dog path
	STDMETHOD_(void, ClearWatchDogPath)(DWORD dwID = -1) PURE;	// if (dwID == -1) clear all watchdog path else clear specific one.

	STDMETHOD_(void, InvalidateLayout)(void) PURE;				// redraw component call 'OnSize' function & invalidate document layout
	STDMETHOD_(void, Show)(BOOL bShow = TRUE) PURE;				// show/hide document
	STDMETHOD_(BOOL, IsVisible)(void) PURE;						// Is document visible ?
};
*/
/*
#ifndef TESTDRIVE_ENTRY
	// TESTDRIVE_DOCUMENT
	__declspec(dllexport) ITDImplDocument* __cdecl RegisterDocument(ITDDocument* pDoc);

	extern ITDSystem*	g_pSystem;

	#define REGISTER_DOCUMENT(DocType)	\
		ITDSystem*	g_pSystem	= NULL; \
		ITDImplDocument* __cdecl RegisterDocument(ITDDocument* pDoc){ \
			g_pSystem	= pDoc->GetSystem();\
			if(g_pSystem->GetVersion() != TESTDRIVE_VERSION) return NULL; \
			return new DocType(pDoc);\
		}

	#define LOGI	g_pSystem->LogInfo
	#define LOGW	g_pSystem->LogWarning
	#define LOGE	g_pSystem->LogError

#endif//TESTDRIVE_ENTRY
*/

#ifdef __cplusplus
};
#endif

#endif//__TESTDRIVE_H__
