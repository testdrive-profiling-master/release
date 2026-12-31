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
#include ".TestDrive_version.inl"
#include "UtilFramework.h"

#define REDIRECT_ARGUMENT(n) (0xFEED0000 | (n))
#define testdrive_interface	 struct

#ifdef __cplusplus
extern "C" {
#endif

testdrive_interface ITDPropertyItem;
typedef bool (*ITDPROPERTY_UPDATE)(ITDPropertyItem *pItem, void *pPrivate);

testdrive_interface ITDPropertyItem
{
	virtual const string &ID(void) const												 = 0;
	virtual const string &Group(void) const												 = 0;
	virtual const string &Value(void) const												 = 0;
	virtual void		  SetValue(const char *sValue)									 = 0;
	virtual void		  Enable(bool bEnable = true)									 = 0;
	virtual void		  Show(bool bShow = true)										 = 0;
	virtual bool		  IsShown(void) const											 = 0;
	virtual void		  RegisterUpdate(ITDPROPERTY_UPDATE func, void *pPrivate = NULL) = 0;
	virtual void		  UpdateConfig(bool bUpdate = true)								 = 0; // true = save to configuration
	virtual void		  AddOption(const char *sOption)								 = 0;
	virtual void		  AllowEdit(bool bEditable = true)								 = 0;
};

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
// E-Mail interface
testdrive_interface ITDMail{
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
testdrive_interface ITDDocument;
/*
class ITDImplSystem;
*/
typedef struct {
	uint64_t uMemorySize;
	uint32_t UserConfig[1022];
} TESTDRIVE_CONFIG;

// System memory interface
testdrive_interface ITDMemory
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

// ITDSystem::ExecuteFile() : a line of the output which has 'sToken' in it
//   iID == 0                : shown in blue
//   iID > 0                 : shown in blue, the result of ExecuteFile() is iID (not after it became negative)
//   iID < 0                 : shown in red, the result of ExecuteFile() is iID
//   iID == TD_TOKEN_WARNING : shown in yellow, the result is not changed
// The list of the tokens is ended by {NULL, 0}.
typedef struct {
	const char *sToken;
	int			iID;
} TD_ERROR_TOKEN;
#define TD_TOKEN_WARNING 0x7FFFFFFF

#define TD_ERROR_TOKENS(...)                                                                                                                    \
	(const TD_ERROR_TOKEN[])                                                                                                                    \
	{                                                                                                                                           \
		__VA_ARGS__, {NULL, 0}                                                                                                                  \
	}

// A text for each language : a list of {language, text}, ended by {NULL, NULL}. (LOCALE_TOKENS adds the end)
//   sLocale : ID of the language, as ITDSystem::GetLocale() ("english", "korea", ...). NULL or "" : the text for the other languages
// .ex) LOCALE_TOKENS({"english", "Compiler"}, {"korea", "..."})
typedef struct {
	const char *sLocale;
	const char *sToken;
} LOCALE_TOKEN;

#define LOCALE_TOKENS(...)                                                                                                                      \
	(const LOCALE_TOKEN[])                                                                                                                      \
	{                                                                                                                                           \
		__VA_ARGS__,                                                                                                                            \
		{                                                                                                                                       \
			NULL, NULL                                                                                                                          \
		}                                                                                                                                       \
	}

// ITDSystem::ExecuteFile() : called for each line of the output (UTF-8), before it is shown.
//   iID    : ID of the error token of the line (0 : no token)
//   return : NULL = show the line as it is, "" = don't show it, others = show this text instead
typedef const char *(*TD_REDIRECT_LOG)(const char *sLog, int iID, void *pPrivate);
typedef bool (*SEARCH_FILE_FUNCTION)(const char *sPath, void *pData);

typedef enum {
	TD_INTERFACE_MAIL,
	TD_INTERFACE_MOVIE,
	TD_INTERFACE_SERIAL,
} TD_INTERFACE;

// TestDrive system interface
testdrive_interface ITDSystem
{
	typedef enum {
		PROFILE_ID_INITIALIZE,
		PROFILE_ID_CHECK,
		PROFILE_ID_CLEANUP,
		PROFILE_ID_SW_COMPILE,
		PROFILE_ID_HW_COMPILE,
	} PROFILE_ID;

	virtual uint64_t	GetVersionHash(void) = 0; // get testdrive version. it must be equal to 'TESTDRIVE_VERSION_HASH'
	virtual const char *GetLocale(void)		 = 0; // get current locale .ex) LANG_KOREAN, LANG_JAPANESE, LANG_ENGLISH
	virtual void		SetTitle(const char *sTitle, const char *sLogoImage = NULL) = 0; // set windows title (MAIN/WORK/DOCUMENT)
	virtual void		ClearConsole(void)											= 0; // clear log output
	virtual void		LogOut(const char *sFormat, ...)							= 0; // put the log message to the output window
	virtual void		LogInfo(const char *sFormat, ...)							= 0; // put info log message to the output window
	virtual void		LogWarning(const char *sFormat, ...)						= 0; // put warning log message to the output window
	virtual void		LogError(const char *sFormat, ...)							= 0; // put error log message to the output window

	virtual bool		RunScript(const char *sFileName)		  = 0; // run *.profile/sp file
	virtual bool		RunScriptBuffer(const char *sFormat, ...) = 0; // run a text of script, made as printf
	// run *.exe/com/bat file, with its output on the console. (return : result of the error tokens, 0 = none, -1 = can't run)
	virtual int ExecuteFile(
		const char *sFileName, const char *sArg = NULL, const char *sWorkDir = NULL, const TD_ERROR_TOKEN *pTokens = NULL,
		TD_REDIRECT_LOG func = NULL, void *pPrivate = NULL) = 0;

	virtual ITDDocument *GetDocument(const char *sID)		= 0; // get document named as 'sID'
	virtual ITDMemory *GetMemory(const char *sName = NULL)	= 0; // get system memory named as 'sName', if(sName == NULL) get first system memory
	virtual double	   GetElapsedTime(uint64_t &llPrevTime) = 0; // get elapsed time from llPrevTime
	// virtual ITDMail* CreateMail(void) = 0;										// create e-mail interface : must call ITDMail::Release when
	// process is terminated virtual ITDMovie* CreateMovieInterface(void) = 0;								// create movie generator interface :
	// must call ITDMovie::Release when process is terminated virtual ITDSerialCom* CreateSerialComInterface(void) = 0;						//
	// create serial communication interface : must call ITDSerialCom::Release when process is terminated

	virtual bool VerilatorCompile(
		const char *sFileName, const char *sWorkDir,
		const char *sOption = NULL) = 0; // using verilator compiler : default option = "-sv -cc --compiler gcc"
	virtual bool CppCheck(const char *sPath, const char *sArgs = NULL) = 0; // CppCheck
	virtual bool CodeInception(
		const char *sTargetFile, const char *sInceptionFile, const char *sTitle = NULL, const char *sAuthor = NULL,
		const char *sVersion = NULL) = 0; // insert code inception to source file
	virtual bool SearchSubPathFile(
		const char *sSearchPath, const char *sFileName, SEARCH_FILE_FUNCTION SearchFunc, void *pPrivateData) = 0; // search sub-tree path

	virtual const char *ProjectPath(void) = 0; // get current project path
	virtual const char *ProjectID(void)	  = 0; // get current project ID
	// virtual void		SendCommand(ITDDocument * pDoc, DWORD command, WPARAM wParam = NULL, LPARAM lParam = NULL) = 0; // must be release
	virtual void   SetForeground(void)						  = 0; // set testdrive program to foreground window
	virtual bool   TryQuit(void)							  = 0; // try to exit testdrive program
	virtual string RetrieveFullPath(const char *sPath = NULL) = 0; // change szPath to full path name

	// sSection(default = "PROJECT")
	virtual int	   GetConfigInt(const char *sKey, int iDefault = 0, const char *sSection = NULL)			 = 0;
	virtual void   SetConfigInt(const char *sKey, int iData, const char *sSection = NULL)					 = 0;
	virtual string GetConfigString(const char *sKey, const char *sDefault = "", const char *sSection = NULL) = 0;
	virtual void   SetConfigString(const char *sKey, const char *sData, const char *sSection = NULL)		 = 0;
};

// Document level implementation template
testdrive_interface ITDImplDocument
{
	ITDImplDocument(void) {}
	virtual ~ITDImplDocument(void) {}
	virtual string OnBeforeNavigate(const char *sURL)
	{
		return sURL;
	} // a link is clicked : the address to go ("" : don't go)
	virtual void OnCompleteNavigate(const char *sURL) {} // a page is loaded
	// A message from another program, through the pipe of the project "\\.\pipe\TestDrive_<name of the default memory>".
	// The program sends "<document ID> <text>" as one message, and it gets the returned text as the answer. (UTF-8)
	virtual string OnCommand(const char *sCommand)
	{
		return "";
	}
	virtual void OnTimer(uint32_t dwID) {}
	virtual void OnWatchDogPath(uint32_t dwID, const char *sPath) {}
	virtual bool OnPropertyUpdate(ITDPropertyItem * pProperty)
	{
		return false;
	};
	virtual void Release(void)
	{
		delete this;
	}
};

// Document level interface
testdrive_interface ITDDocument
{
	virtual const char		*DocumentID(void)						  = 0; // get document ID
	virtual const char		*DocumentTitle(const char *sTitle = NULL) = 0; // get/set current document name
	virtual ITDImplDocument *GetImplementation(void)				  = 0; // get system application implementation

	virtual void			 SetRoot(const char *sRootPath) = 0; // set the folder of the page (NULL : the current folder)
	virtual void			 SetPage(const char *sURL)		= 0; // set the page (html file in the folder of SetRoot)

	virtual bool			 CallJScript(const char *sFormat, ...) = 0;

	virtual void			 Lock(void)		= 0; // lock this document and reference count++
	virtual void			 UnLock(void)	= 0; // unlock this document and reference count--
	virtual bool			 IsLocked(void) = 0; // Is reference count zero?
#define LOCK ITDDocumentLock(this)

	// ITDPropertyItem* AddPropertyData(PROPERTY_TYPE Type, uint32_t iID, const char* sName, uint32_t_PTR pData, const char* sDesc = NULL)  = 0;
	// // add new property data
	// Add an item to the properties view, in the group of this document. (an item of the same ID is replaced)
	//   sID          : ID of the item (NULL : "@<order of the item in the group, from 0>")
	//   pName        : name of the item, for each language (LOCALE_TOKENS)
	//   sType        : "text", "number", "password", "bool"("True"/"False")
	//   sValue       : the first value
	//   pDescription : shown at the bottom of the view, when the item is selected (LOCALE_TOKENS, or NULL)
	// Values to choose : ITDPropertyItem::AddOption(), read only : ITDPropertyItem::AllowEdit(false)
	// The item belongs to the view : it is valid until ClearProperty(), or the document is closed.
	// A change by the user is told by ITDImplDocument::OnPropertyUpdate().
	virtual ITDPropertyItem *AddProperty(
		const char *sID, const LOCALE_TOKEN *pName, const char *sType, const char *sValue, const LOCALE_TOKEN *pDescription = NULL) = 0;
	virtual ITDPropertyItem *GetProperty(const char *sID) = 0; // the item of an ID, which is added by AddPropertyItem() (NULL : no such item)
	virtual void			 ClearProperties(void)		  = 0; // clear document's property items

	virtual void			 SetForeground(void)	 = 0; // set foreground document
	virtual void			 Show(bool bShow = true) = 0; // show/hide document
	virtual bool			 IsVisible(void)		 = 0; // Is visible document?
	virtual bool			 IsForeground(void)		 = 0; // Is foreground document?

	virtual void			 SetTimer(UINT nIDEvent, UINT nElapse) = 0; // set time event, and it will call the ITDImplDocument::OnCommand
	virtual void			 KillTimer(UINT nIDEvent)			   = 0; // kill timer event

	virtual bool			 AddWatchDogPath(const char *sPath, uint32_t dwID = 0, bool bSearchSubDir = false) = 0; // add watch-dog path
	virtual void			 ClearWatchDogPath(uint32_t dwID = -1) = 0; // if (dwID == -1) clear all watchdog path else clear specific one.

	virtual int				 GetConfigInt(const char *sKey, int iDefault = 0)				= 0; // get integer value from configuration file
	virtual void			 SetConfigInt(const char *sKey, int iSetValue)					= 0; // set integer value from configuration file
	virtual string			 GetConfigString(const char *sKey, const char *sDefault = NULL) = 0; // get string from configuration file
	virtual void			 SetConfigString(const char *sKey, const char *sStr)			= 0; // set string from configuration file

	ITDPropertyItem *AddPropertyString(
			const char *sID, const LOCALE_TOKEN *pName, cstring& sData, const LOCALE_TOKEN *pDescription = NULL) {
		ITDPropertyItem *pItem = AddProperty(sID, pName, "text", sData.c_str(), pDescription);
		if(pItem) {
			ITDPROPERTY_UPDATE func = (ITDPROPERTY_UPDATE)+[](ITDPropertyItem *pItem, cstring *pStr) -> bool {
				*pStr = pItem->Value().c_str();
				return true;
			};
			pItem->RegisterUpdate(func, &sData);
			func(pItem, &sData);
		}
		return pItem;
	}
	ITDPropertyItem *AddPropertyBool(
			const char *sID, const LOCALE_TOKEN *pName, bool& bData, const LOCALE_TOKEN *pDescription = NULL) {
		ITDPropertyItem *pItem = AddProperty(sID, pName, "bool", bData ? "True" : "False", pDescription);
		if(pItem) {
			ITDPROPERTY_UPDATE func = (ITDPROPERTY_UPDATE)+[](ITDPropertyItem *pItem, bool *pBool) -> bool {
				*pBool = (pItem->Value() == "True");
				return true;
			};
			pItem->RegisterUpdate(func, &bData);
			func(pItem, &bData);
		}
		return pItem;
	}
	ITDPropertyItem *AddPropertyInt(
			const char *sID, const LOCALE_TOKEN *pName, int& iData, const LOCALE_TOKEN *pDescription = NULL) {
		cstring sVal;
		sVal.Format("%d", iData);
		ITDPropertyItem *pItem = AddProperty(sID, pName, "number", sVal.c_str(), pDescription);
		if(pItem) {
			ITDPROPERTY_UPDATE func = (ITDPROPERTY_UPDATE)+[](ITDPropertyItem *pItem, int *pInt) -> bool {
				*pInt = atoi(pItem->Value().c_str());
				return true;
			};
			pItem->RegisterUpdate(func, &iData);
			func(pItem, &iData);
		}
		return pItem;
	}
	ITDPropertyItem *AddPropertyPassword(
			const char *sID, const LOCALE_TOKEN *pName, cstring& sPassword, const LOCALE_TOKEN *pDescription = NULL) {
		ITDPropertyItem *pItem = AddProperty(sID, pName, "password", sPassword.c_str(), pDescription);
		if(pItem) {
			ITDPROPERTY_UPDATE func = (ITDPROPERTY_UPDATE)+[](ITDPropertyItem *pItem, cstring *pPassword) -> bool {
				*pPassword = pItem->Value();
				return true;
			};
			pItem->RegisterUpdate(func, &sPassword);
			func(pItem, &sPassword);
		}
		return pItem;
	}
};

class ITDDocumentLock
{
	ITDDocument *m_pDoc;

public:
	explicit ITDDocumentLock(ITDDocument *pDoc) : m_pDoc(pDoc)
	{
		if (m_pDoc)
			m_pDoc->Lock();
	}
	~ITDDocumentLock(void)
	{
		if (m_pDoc)
			m_pDoc->UnLock();
	}
	ITDDocumentLock(const ITDDocumentLock &)			= delete;
	ITDDocumentLock &operator=(const ITDDocumentLock &) = delete;
	static void		*operator new(size_t)				= delete;
};

#ifndef TESTDRIVE_MAINFRAME
// TESTDRIVE_DOCUMENT : functions which the dll of a document gives to TestDrive. (made by REGISTER_DOCUMENT)
__declspec(dllexport) uint64_t __cdecl		   TestDriveVersionHash(void);
__declspec(dllexport) ITDImplDocument *__cdecl RegisterDocument(ITDSystem *pSystem, ITDDocument *pDoc, const char *sParam);

extern ITDSystem							  *g_pSystem;

// 'DocType' : class of ITDImplDocument, with the constructor 'DocType(ITDDocument *pDoc, const char *sParam)'
#	define REGISTER_DOCUMENT(DocType)                                                                                                          \
		ITDSystem		*g_pSystem = NULL;                                                                                                      \
		uint64_t __cdecl TestDriveVersionHash(void)                                                                                             \
		{                                                                                                                                       \
			return TESTDRIVE_VERSION_HASH;                                                                                                      \
		}                                                                                                                                       \
		ITDImplDocument *__cdecl RegisterDocument(ITDSystem *pSystem, ITDDocument *pDoc, const char *sParam)                                    \
		{                                                                                                                                       \
			g_pSystem = pSystem;                                                                                                                \
			try {                                                                                                                               \
				return new DocType(pDoc, sParam);                                                                                               \
			} catch (...) {                                                                                                                     \
				return NULL;                                                                                                                    \
			}                                                                                                                                   \
		}

#	define LOG	 g_pSystem->LogOut
#	define LOGI g_pSystem->LogInfo
#	define LOGW g_pSystem->LogWarning
#	define LOGE g_pSystem->LogError

#endif // TESTDRIVE_MAINFRAME

#ifdef __cplusplus
};
#endif

#endif //__TESTDRIVE_H__
