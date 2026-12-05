//================================================================================
// Copyright (c) 2013 ~ 2025. HyungKi Jeong(clonextop@gmail.com)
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
// Title : System manager
// Rev.  : 1/16/2025 Thu (clonextop@gmail.com)
//================================================================================
#include "System.h"
#include "VirtualDisplayConfig.h"
#include <tchar.h>
#include <list>
using namespace std;

typedef struct {
	cstring sName;
	cstring sTag;
} DEFINITION;

typedef list<DEFINITION> DEFINITION_LIST;

static bool		 CheckHeaderDefinition(const char *sFilePath, const char* sName, const char* sContent)
{
	bool	 bMatched = false;
	cstring sNameAnsi(sName);
	{
		FILE *fp = fopen(sFilePath, "rt");
		char  sLine[4096];

		if (fp) {
			while (fgets(sLine, 4096, fp)) {
				char *pTok = strstr(sLine, sNameAnsi);

				if (pTok) {
					cstring sName(pTok + sNameAnsi.Length());
					sName.TrimLeft(" \t");
					sName.TrimRight(" \t\r\n/");

					if (!sName.Compare(sContent))
						bMatched = true;

					break;
				}
			}

			fclose(fp);
		}
	}
	return bMatched;
}

void System::UpdateDefaultSystemConfigHeader(void)
{
	DEFINITION_LIST DefList;
	cstring			sDefaultSystemName = g_pSystem->GetMemory()->Name();
	cstring			sDefaultDisplayName;
	cstring			sHeaderFileName(g_pSystem->RetrieveFullPath("$(PROJECT)Application/include/DefaultSystemConfig.h"));
	sDefaultDisplayName.Format("%s_Display", sDefaultSystemName.c_str());
	// Update TestDrive configuration
	sDefaultSystemName.SetEnvironment("SYSTEM_MEMORY_NAME");
	sDefaultDisplayName.SetEnvironment("DISPLAY_MEMORY_NAME");
	// make definition list
	{
		DEFINITION def;
		// system memory name
		def.sName = _T("TESTDRIVE_MEMORY_SYSTEM_NAME");
		def.sTag.Format("\"%s\"", sDefaultSystemName.c_str());
		DefList.push_back(def);
		// system memory size
		def.sName = _T("TESTDRIVE_MEMORY_SYSTEM_SIZE");
		def.sTag.Format("0x%08X", m_pSystemConfig->uMemorySize);
		DefList.push_back(def);
		// display memory name
		def.sName = _T("TESTDRIVE_MEMORY_DISPLAY_NAME");
		def.sTag.Format("\"%s\"", sDefaultDisplayName.c_str());
		DefList.push_back(def);
		// display memory size
		def.sName = _T("TESTDRIVE_MEMORY_DISPLAY_SIZE");
		{
			ITDMemory *pDisplay = g_pSystem->GetMemory(sDefaultDisplayName);
			DisplayConfig *pDisplayConfig = (DisplayConfig *)pDisplay ? (DisplayConfig *)pDisplay->GetConfig() : NULL;

			if (pDisplayConfig) {
				def.sTag.Format("0x%08X", pDisplayConfig->uMemorySize);
				DefList.push_back(def);
			}
		}
	}
	// header source match checking
	{
		bool bMatched = true;

		for (DEFINITION_LIST::iterator i = DefList.begin(); i != DefList.end() && bMatched; i++) {
			bMatched &= CheckHeaderDefinition(sHeaderFileName, i->sName.c_str(), i->sTag.c_str());
		}

		if (bMatched)
			return;
	}

	// update header, if not same default system name
	{
		FILE *fp = fopen(sHeaderFileName, "wt");

		if (fp) {
			for (DEFINITION_LIST::iterator i = DefList.begin(); i != DefList.end(); i++) {
				cstring sLine;
				sLine.Format("#define %-40s %s\n", i->sName.c_str(), i->sTag.c_str());
				fputs(sLine.c_str(), fp);
			}

			fclose(fp);
		}
	}
}
