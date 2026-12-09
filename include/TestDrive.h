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

#define REDIRECT_ARGUMENT(n) (0xFEED0000 | (n))

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
	COLORTYPE_ALPHA,		   // A8
	COLORTYPE_LUMINANCE,	   // L8
	COLORTYPE_LUMINANCE_ALPHA, // L8A8
	COLORTYPE_RGB_565,		   // R5G6B5
	COLORTYPE_RGBA_4444,	   // R4G4B4A4
	COLORTYPE_RGBA_5551,	   // R5G5B5A1
	COLORTYPE_RGB_888,		   // R8G8B8
	COLORTYPE_ABGR_8888,	   // A8B8G8R8
	COLORTYPE_RGBA_8888,	   // R8G8B8A8
	COLORTYPE_ARGB_8888,	   // A8R8G8B8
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
interface ITDDocument;
/*
class ITDImplSystem;
*/
typedef struct {
	uint64_t dwMemorySize;
	uint32_t UserConfig[1022];
} TESTDRIVE_CONFIG;

// System memory interface
interface ITDMemory
{
	virtual bool	 Create(uint64_t dwByteSize, const char *sName = NULL)	 = 0; // create system memory with size
	virtual void	 Release(void)											 = 0; // delete system memory
	virtual bool	 IsInitialized(void)									 = 0; // is system memory existed?
	virtual uint64_t Size(void)												 = 0; // get memory byte size
	virtual bool	 IsValidAddress(uint64_t dwAddress)						 = 0; // get address validation
	virtual uint8_t *GetPointer(uint64_t dwAddress = 0, uint64_t dwSize = 0) = 0; // get pointer from address and size definition
	virtual bool	 LoadFile(const char *sFileName, uint64_t offset)		 = 0; // set memory from description file
	virtual bool	 SaveFile(const char *sFileName, uint64_t offset, uint64_t size, bool bCompress = true) = 0; // save memory to file
	virtual bool	 LoadImage(
		const char *sFileName, uint64_t dwOffset, COLORFORMAT iColorType, uint32_t stride = 0) = 0; // load memory from image file
	virtual bool StoreImage(
		const char *sFileName, uint64_t dwOffset, uint32_t dwWidth, uint32_t dwHeight, COLORFORMAT iColorType, bool bStoreAlpha = FALSE,
		uint32_t stride = 0)				  = 0; // save memory to image file
	virtual TESTDRIVE_CONFIG *GetConfig(void) = 0;
	virtual const char		 *Name(void)	  = 0;
};

typedef const char *(*TD_REDIRECT_LOG)(const char *lpszLog, int iID);
typedef bool (*SEARCH_FILE_FUNCTION)(const char *sPath, void *pData);

typedef enum {
	TD_INTERFACE_MAIL,
	TD_INTERFACE_MOVIE,
	TD_INTERFACE_SERIAL,
} TD_INTERFACE;

// TestDrive system interface
interface ITDSystem
{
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
		SYSMSG_NONE = -1,
	} SYSMSG_ID;

	virtual DWORD		GetVersion(void) = 0; // get testdrive version. it must be equal to 'TESTDRIVE_VERSION'
	virtual const char *GetLocale(void)	 = 0; // get current locale .ex) LANG_KOREAN, LANG_JAPANESE, LANG_ENGLISH
	virtual void		SetTitle(const char *sTitle, const char *sLogoImage = NULL) = 0; // set windows title (MAIN/WORK/DOCUMENT)
	// virtual void SetProfile(PROFILE_ID id, const char* sFileName) = 0;				// set default profile slot. (If sFileName is NULL, id's
	// profile slot will be removed.)
	/*
	virtual void ClearLog(void)										  = 0; // clear log output message windows
	virtual void LogOut(const char *sMsg, SYSMSG_ID id = SYSMSG_INFO) = 0; // put the log message to the output window
	virtual void LogInfo(const char *sFormat, ...)					  = 0; // put info log message to the output window
	virtual void LogWarning(const char *sFormat, ...)				  = 0; // put warning log message to the output window
	virtual void LogError(const char *sFormat, ...)					  = 0; // put error log message to the output window
	virtual bool RunProfile(const char *sFileName)					  = 0; // run *.profile/sp file
	virtual int	 ExecuteFile(
		const char *sFileName, const char *sArg, TD_REDIRECT_LOG func, const char *sWorkDir, ...) = 0; // run *.exe/com/bat file
	// virtual ITDImplSystem* GetImplementation(void) = 0;							// get current system application implementation
	// virtual ITDDocument* GetDocument(const char* sName) = 0;						// get document named as 'sName'
	// virtual ITDMemory* GetMemory(const char* sName = NULL, bool bForced = false) = 0;		// get system memory named as 'sName', if(sName
	// == NULL) get first system memory, if(can't find memory && bForced) return new memory
	virtual double GetElapsedTime(LONGLONG & llPrevTime) = 0; // get elapsed time from llPrevTime
	// virtual ITDMail* CreateMail(void) = 0;										// create e-mail interface : must call ITDMail::Release when
	// process is terminated virtual ITDMovie* CreateMovieInterface(void) = 0;								// create movie generator interface :
	// must call ITDMovie::Release when process is terminated virtual ITDSerialCom* CreateSerialComInterface(void) = 0;						//
	// create serial communication interface : must call ITDSerialCom::Release when process is terminated
	virtual PVOID CreateInterface(TD_INTERFACE td_inf) = 0; // create extended interface

	virtual bool  VerilatorCompile(
		const char *sFileName, const char *sWorkDir,
		const char *sOption = NULL) = 0; // using verilator compiler : default option = "-sv -cc --compiler msvc"
	virtual bool		GTKWave(const char *sCommandLine, const char *sWorkDir = NULL) = 0; // use gtkwave
	virtual bool		CppCheck(const char *sPath, const char *sArgs = NULL)		   = 0; // CppCheck
	virtual void		PeekAndPumpMessage(void)									   = 0; // pump message function for long-term execution
	virtual const char *GetProjectPath(void)										   = 0; // get current project path
	// virtual void Speak(const char* msg, DWORD flags = SPEAK_DEFAULT) = 0;				// TTS speaking
	virtual void		SendCommand(ITDDocument * pDoc, DWORD command, WPARAM wParam = NULL, LPARAM lParam = NULL) = 0; // must be release
	virtual void		SetForeground(void)						   = 0; // set testdrive program to foreground window
	virtual const char *RetrieveFullPath(const char *sPath = NULL) = 0; // change szPath to full path name
	virtual bool		TryQuit(void)							   = 0; // try to exit testdrive program
	virtual bool		CodeInception(
		const char *sTargetFile, const char *sInceptionFile, const char *sTitle = NULL, const char *sAuthor = NULL,
		const char *sVersion = NULL)												= 0; // insert code inception to source file
	virtual bool SearchSubPathFile(
		const char *sSearchPath, const char *sFileName, SEARCH_FILE_FUNCTION SearchFunc, void *pData) = 0; // search sub-tree path

	virtual int			GetConfigInt(const char *sKey, int iDefault = 0)	 = 0;
	virtual void		SetConfigInt(const char *sKey, int iData)			 = 0;
	virtual string GetConfigString(const char *sKey, const char *sDefault = "")					 = 0;
	virtual void		SetConfigString(const char *sKey, const char *sData) = 0;
	*/
};

/*
// Document level implementation template
interface ITDImplDocument{
	STDMETHOD_(BOOL, OnCommand)(DWORD command, WPARAM wParam = NULL, LPARAM lParam = NULL) PURE;	// command input from system application or
other documentations STDMETHOD_(void, OnViewUpdate)(ITDBuffer* pBuffer) PURE;	// from buffer controls STDMETHOD_(BOOL,
OnPropertyUpdate)(ITDPropertyData* pProperty) PURE;	// from properties window STDMETHOD_(void, OnSize)(int width, int height) PURE;		// view
window size change STDMETHOD_(void, OnShow)(BOOL bShow) PURE;					// show window STDMETHOD_(void, Release)(void) PURE;
// release this object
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
*/
#define TD_EXTERNAL_COMMAND                                                                                                                     \
	((uint32_t)-1) // SendMessage(WM_USER,--) from external, it represent on ITDImplDocument::OnCommand(EXTERNAL_COMMAND,--)

// Document level interface
interface ITDDocument
{
	virtual const char *DocumentTitle(const char *sID, const char *sTitle = NULL) = 0; // get/set current document name
	// ITDImplDocument* GetImplementation(void)  = 0;	// get system application implementation
	virtual ITDSystem *GetSystem(void) = 0; // get system control interface

	/*
		virtual ITDBuffer* GetBuffer(const char* sName)  = 0;	// get buffer object
		virtual ITDReport* GetReport(const char* sName)  = 0;	// get report object
		virtual ITDChart* GetChart(const char* sName)  = 0;		// get chart object
		virtual ITDButton* GetButton(const char* sName)  = 0;	// get button object
		virtual ITDHtml* GetHtml(const char* sName)  = 0;	// get button object
		virtual ITDBuffer* CreateBuffer(const char* sName, int x, int y, int width, int height)  = 0;		// create buffer object
		virtual ITDReport* CreateReport(const char* sName, int x, int y, int width, int height)  = 0;		// create report object
		virtual ITDButton* CreateButton(const char* sName, int x, int y, int width, int height)  = 0;		// create button object
		virtual ITDHtml* CreateHtml(const char* sName, int x, int y, int width, int height, BOOL bWebView2 = FALSE)  = 0;			// create
	   HTML object
	*/

	virtual void Lock(void)												   = 0; // lock this document and reference count++
	virtual void UnLock(void)											   = 0; // unlock this document and reference count--
	virtual bool IsLocked(void)											   = 0; // Is reference count zero?
	virtual void SetAutoClose(bool bClose = true)						   = 0; // auto close when reference count is zero
	virtual void SetDescription(const char *sDesc)						   = 0; // set document description
	virtual int	 GetConfigInt(const char *sKeyName, int iDefaultValue = 0) = 0; // get integer value from configuration file
	virtual void SetConfigInt(const char *sKeyName, int iSetValue)		   = 0; // set integer value from configuration file
	virtual void GetConfigString(
		const char *sKeyName, const char *sStr, uint32_t dwSize, const char *sDefault = NULL) = 0; // get string from configuration file
	virtual void SetConfigString(const char *sKeyName, const char *sStr)					  = 0; // set string from configuration file

	virtual void ClearAllProperty(void) = 0; // clear all property data
	// ITDPropertyData* AddPropertyData(PROPERTY_TYPE Type, uint32_t iID, const char* sName, uint32_t_PTR pData, const char* sDesc = NULL)  = 0;
	// // add new property data

	virtual void SetTimer(UINT nIDEvent, UINT nElapse) = 0; // set time event, and it will call the ITDImplDocument::OnCommand
	virtual void KillTimer(UINT nIDEvent)			   = 0; // kill timer event

	virtual HWND GetWindowHandle(void)															   = 0; // get document window handle
	virtual void SetForegroundDocument(void)													   = 0; // set foreground document
	virtual void AddWatchDogPath(const char *sPath, uint32_t dwID = 0, bool bSearchSubDir = false) = 0; // add watch-dog path
	virtual void ClearWatchDogPath(uint32_t dwID = -1) = 0; // if (dwID == -1) clear all watchdog path else clear specific one.

	virtual void InvalidateLayout(void)	 = 0; // redraw component call 'OnSize' function & invalidate document layout
	virtual void Show(bool bShow = true) = 0; // show/hide document
	virtual bool IsVisible(void)		 = 0; // Is document visible ?
};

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

#endif //__TESTDRIVE_H__
