//================================================================================
// Copyright (c) 2013 ~ 2026. HyungKi Jeong(clonextop@gmail.com)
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
// Title : utility framework
// Rev.  : 12/3/2026 Thu (clonextop@gmail.com)
//================================================================================
#include "STDInterface.h"
#ifdef WIN32
#	include <windows.h> // must be included before 'using namespace std' in cstring.h (std::byte conflict)
#endif
// cstrings
#include "cstring.h"
#include <stdarg.h>
#include <errno.h>
#include <vector>
#include <filesystem>
#ifndef UNUSE_CSTRING_ICONV
#	include <iconv.h>
#endif
namespace fs = std::filesystem;

// All strings in cstring are treated as UTF-8.
// On Windows, every OS call goes through the wide(UTF-16) API with these helpers.
#ifdef WIN32
// UTF-8 -> UTF-16 (a string that is not valid UTF-8 is read as the ANSI code page : legacy input)
static std::wstring __Utf8ToWide(const char *s)
{
	std::wstring ws;

	if (s && *s) {
		UINT  cp	= CP_UTF8;
		DWORD flags = MB_ERR_INVALID_CHARS;
		int	  iLen	= MultiByteToWideChar(cp, flags, s, -1, NULL, 0);

		if (iLen <= 0) {
			cp	  = CP_ACP;
			flags = 0;
			iLen  = MultiByteToWideChar(cp, flags, s, -1, NULL, 0);
		}

		if (iLen > 1) {
			ws.resize(iLen);
			MultiByteToWideChar(cp, flags, s, -1, &ws[0], iLen);
			ws.resize(iLen - 1); // remove null terminator
		}
	}

	return ws;
}

// UTF-16 -> UTF-8
static std::string __WideToUtf8(const wchar_t *ws)
{
	std::string s;

	if (ws && *ws) {
		int iLen = WideCharToMultiByte(CP_UTF8, 0, ws, -1, NULL, 0, NULL, NULL);

		if (iLen > 1) {
			s.resize(iLen);
			WideCharToMultiByte(CP_UTF8, 0, ws, -1, &s[0], iLen, NULL, NULL);
			s.resize(iLen - 1); // remove null terminator
		}
	}

	return s;
}
#endif

static fs::path __ToPath(const std::string &s)
{
#ifdef WIN32
	return fs::path(__Utf8ToWide(s.c_str()));
#else
	return fs::path(s);
#endif
}

static std::string __FromPath(const fs::path &path)
{
#ifdef WIN32
	return __WideToUtf8(path.wstring().c_str());
#else
	return path.string();
#endif
}

cstring::cstring(void) {}

cstring::cstring(const string &s)
{
	if (s.c_str())
		m_sStr = s.c_str();
}

cstring::cstring(const char *s)
{
	if (s)
		m_sStr = s;
}

cstring::cstring(const char *s, size_t size)
{
	if (s)
		m_sStr.assign(s, size);
}

#ifndef UNUSE_CSTRING_ICONV
cstring::cstring(const wchar_t *s) : cstring(s, s ? wcslen(s) : 0) {}

cstring::cstring(const wchar_t *s, size_t size)
{
	Append(s, size);
}
#endif

cstring::~cstring(void) {}

bool cstring::operator>=(const cstring &s) const
{
	return Compare(s) <= 0;
}

bool cstring::operator<=(const cstring &s) const
{
	return Compare(s) >= 0;
}

bool cstring::operator>(const cstring &s) const
{
	return Compare(s) < 0;
}

bool cstring::operator<(const cstring &s) const
{
	return Compare(s) > 0;
}

bool cstring::operator==(const char *s) const
{
	if (!s)
		return false;

	return Compare(s) == 0;
}

bool cstring::operator!=(const char *s) const
{
	if (!s)
		return false;

	return Compare(s) != 0;
}

bool cstring::operator==(const cstring &s) const
{
	return Compare(s.c_str()) == 0;
}

bool cstring::operator!=(const cstring &s) const
{
	return Compare(s.c_str()) != 0;
}

bool operator==(const char *s1, const cstring &s2)
{
	return s2 == s1;
}

bool operator!=(const char *s1, const cstring &s2)
{
	return s2 != s1;
}

cstring &cstring::operator=(const char *s)
{
	if (s)
		m_sStr = s;
	else
		m_sStr.clear();

	return *this;
}

cstring &cstring::operator+=(const char *s)
{
	if (s)
		m_sStr += s;

	return *this;
}

cstring &cstring::operator+=(char ch)
{
	m_sStr += ch;
	return *this;
}

cstring cstring::operator+(const char *s) const
{
	cstring sStr(m_sStr);

	if (s)
		sStr += s;

	return sStr;
}

char &cstring::operator[](int iIndex)
{
	return m_sStr[iIndex];
}

#ifndef UNUSE_CSTRING_ICONV
cstring::operator wstring(void) const
{
	wstring wStr;
	size_t	in_size = Length();
	if (in_size) {
		iconv_t it = iconv_open("WCHAR_T", "UTF-8");

		if (it == (iconv_t)(-1))
			return wStr;

		size_t	 out_size = in_size * sizeof(wchar_t);
		wchar_t *ws		  = new wchar_t[in_size];
		char	*in_s	  = (char *)m_sStr.c_str();

		while (in_size) {
			char  *out_s	 = (char *)ws;
			size_t left_size = out_size;
			size_t res		 = iconv(it, &in_s, &in_size, &out_s, &left_size);
			wStr.append(ws, (out_size - left_size) / sizeof(wchar_t));

			if (res == (size_t)-1 && errno != E2BIG) {
				if (errno == EILSEQ && in_size) { // skip an invalid byte
					in_s++;
					in_size--;
				} else
					break; // incomplete sequence at the end, etc.
			}
		}
		delete[] ws;
		iconv_close(it);
	}
	return wStr;
}
#endif

// compare unsigned decimal numbers at the head of each string without overflow
// returns 1(s1 > s2), 0(same value), -1(s1 < s2)
static int __CompareNumber(const char *s1, const char *s2)
{
	while (*s1 == '0') s1++;
	while (*s2 == '0') s2++;

	size_t iLen1 = 0, iLen2 = 0;
	while (isdigit((unsigned char)s1[iLen1])) iLen1++;
	while (isdigit((unsigned char)s2[iLen2])) iLen2++;

	if (iLen1 != iLen2)
		return (iLen1 > iLen2) ? 1 : -1;

	int iCmp = strncmp(s1, s2, iLen1);
	return (iCmp > 0) ? 1 : ((iCmp < 0) ? -1 : 0);
}

int cstring::Compare(const char *s) const
{
	if (!s)
		s = "";

	const char *s1 = c_str();
	const char *s2 = s;

	for (;;) {
		char c1 = *s1;
		char c2 = *s2;

		if (!c1 && !c2)
			return 0;

		bool bNumber = isdigit((unsigned char)c1) && isdigit((unsigned char)c2);

		if (bNumber) {
			int iCmp = __CompareNumber(s1, s2);

			if (iCmp)
				return (iCmp > 0) ? -1 : 1;
		}

		if (c1 != c2) // includes the same number with different notation. ex) "01" and "1"
			return (c1 > c2) ? -1 : 1;

		s1++;
		s2++;
	}

	return 0;
}

bool cstring::CompareFront(const char *s) const
{
	if (!s || !*s || m_sStr.empty())
		return false;

	return (m_sStr.find(s) == 0);
}

bool cstring::CompareBack(const char *s) const
{
	if (!s || !*s || m_sStr.empty())
		return false;

	int64_t iPos = m_sStr.rfind(s);

	if (iPos < 0)
		return false;

	return (iPos == (int64_t)(Length() - strlen(s)));
}

bool cstring::CutFront(const char *s, bool bRecursive)
{
	if (s && *s && !m_sStr.empty()) {
		int iPos = bRecursive ? m_sStr.rfind(s) : m_sStr.find(s);

		if (iPos >= 0) {
			m_sStr.erase(0, iPos + strlen(s));
			return true;
		}
	}

	return false;
}

bool cstring::CutBack(const char *s, bool bRecursive)
{
	if (s && *s && !m_sStr.empty()) {
		int iPos = bRecursive ? m_sStr.find(s) : m_sStr.rfind(s);

		if (iPos >= 0) {
			m_sStr.erase(iPos, -1);
			return true;
		}
	}

	return false;
}

bool cstring::DeleteFront(const char *s)
{
	if (s && *s && !m_sStr.empty()) {
		int iPos = m_sStr.find(s);

		if (iPos >= 0) {
			m_sStr.erase(iPos, strlen(s));
			return true;
		}
	}

	return false;
}
bool cstring::DeleteBack(const char *s)
{
	if (s && *s && !m_sStr.empty()) {
		int iPos = m_sStr.rfind(s);

		if (iPos >= 0) {
			m_sStr.erase(iPos, strlen(s));
			return true;
		}
	}

	return false;
}

bool cstring::DeleteBlock(const char *sExpression, int iPos)
{
	cstring s;
	return FindVariableString(s, sExpression, iPos) >= 0;
}

// search string with bypass brackets on string
static bool __RetrieveBracketString(const char *sSearch, int &iPos, const char *sEnd)
{
	bool bString = (strcmp(sEnd, "\"") == 0);
	int	 iLen	 = strlen(sEnd);

	for (;; iPos++) {
		switch (sSearch[iPos]) {
		case '\0':
			return false;
			break;

		case '(':
			if (bString)
				break;

			iPos++;

			if (!__RetrieveBracketString(sSearch, iPos, ")"))
				return false;

			break;

		case '{':
			if (bString)
				break;

			iPos++;

			if (!__RetrieveBracketString(sSearch, iPos, "}"))
				return false;

			break;

		case '[':
			if (bString)
				break;

			iPos++;

			if (!__RetrieveBracketString(sSearch, iPos, "]"))
				return false;

			break;

		case '\"':
			if (bString)
				return true;

			iPos++; // skip opening quote

			if (!__RetrieveBracketString(sSearch, iPos, "\""))
				return false;

			break;

		case '\\':
			iPos++; // skip escaped character. ex) \" in string

			if (!sSearch[iPos])
				return false;

			break;

		default:
			if (bString)
				break;

			if (!strncmp(&sSearch[iPos], sEnd, iLen))
				return true;

			break;
		}
	}

	return false;
}

int cstring::FindVariableString(cstring &sVar, const char *sExpression, int iPos)
{
	if (sExpression) {
		cstring sStart = sExpression;
		cstring sEnd   = sExpression;
		int		iIndex;

		if ((iIndex = sStart.find("*")) > 0) {
			// seperate start/end tag
			sStart.erase(iIndex, -1);
			sEnd.erase(0, iIndex + 1);

			if (sStart.size() && sEnd.size() && (iPos = find(sStart, iPos)) >= 0) {
				// find end TAG (the string is not modified until it is found)
				int iVarPos = iPos + sStart.size();
				int iEnd	= iVarPos;

				if (__RetrieveBracketString(m_sStr.c_str(), iEnd, sEnd) && iEnd > iVarPos) {
					sVar = m_sStr.substr(iVarPos, iEnd - iVarPos).c_str();
					erase(iPos, (iEnd - iPos) + sEnd.size()); // delete start TAG ~ end TAG
					return iPos;
				}
			}
		}
	}

	return -1;
}

int cstring::FindNameString(const char *sName, int iPos)
{
	if (sName) {
		int iLen = strlen(sName);

		if (iLen) {
		RETRY:
			iPos = find(sName, iPos);

			if (iPos >= 0) {
				char ch;

				// front check
				if (iPos > 0) {
					ch = m_sStr[iPos - 1];

					if (ch == '_' || isalpha(ch) || isdigit(ch)) {
						iPos += iLen;
						goto RETRY;
					}
				}

				// back check
				ch = m_sStr[iPos + iLen];

				if (ch == '_' || isalpha(ch) || isdigit(ch)) {
					iPos += iLen;
					goto RETRY;
				}

				return iPos;
			}
		}
	}

	return -1;
}

void cstring::MakeUpper(void)
{
	int iLen = Length();

	for (int i = 0; i < iLen; i++) {
		m_sStr[i] = toupper(m_sStr[i]);
	}
}

void cstring::MakeLower(void)
{
	int iLen = Length();

	for (int i = 0; i < iLen; i++) {
		m_sStr[i] = tolower(m_sStr[i]);
	}
}

bool cstring::MakeFullPath(bool bCanonical)
{
	bool bRet = false;
	DispatchEnvironment();

	if (!IsEmpty()) {
		std::error_code ec;
		fs::path		rel_path = __ToPath(m_sStr);
		fs::path		abs_path = bCanonical ? fs::canonical(rel_path, ec) : fs::absolute(rel_path, ec);

		if (!ec) {
			if (bCanonical && fs::is_directory(abs_path)) {
				abs_path /= "";	// add '/' or '\'
				bRet = true;
			}
			m_sStr = __FromPath(abs_path);
		}
	}
	return bRet;
}

bool cstring::Replace(const char *sSearch, const char *sReplace, bool bRecursive)
{
	bool bRet		= false;
	int	 iPos		= 0;
	int	 iSearchLen = sSearch ? strlen(sSearch) : 0;

	if (sSearch != NULL && iSearchLen != 0) {
		int iReplaceLen = sReplace ? strlen(sReplace) : 0;

		while ((iPos = m_sStr.find(sSearch, iPos)) >= 0) {
			bRet = true;
			m_sStr.erase(iPos, iSearchLen);

			if (iReplaceLen) {
				m_sStr.insert(iPos, sReplace);
				iPos += iReplaceLen;
			}

			if (!bRecursive)
				break;
		}
	}

	return bRet;
}

bool cstring::ReplaceVariable(const char *sSearch, const char *sReplace)
{
	bool bRet		= false;
	int	 iPos		= 0;
	int	 iSearchLen = sSearch ? strlen(sSearch) : 0;

	if (sSearch != NULL && iSearchLen != 0) {
		int iReplaceLen = sReplace ? strlen(sReplace) : 0;

		while ((iPos = m_sStr.find(sSearch, iPos)) >= 0) {
			// pre-fix error check
			if (iPos) {
				char ch = m_sStr[iPos - 1];

				if (isalpha(ch) || isdigit(ch) || ch == '_') {
					iPos += iSearchLen;
					continue;
				}
			}

			// post-fix error check
			if ((size_t)(iPos + iSearchLen) < m_sStr.length()) {
				char ch = m_sStr[iPos + iSearchLen];

				if (isalpha(ch) || isdigit(ch) || ch == '_') {
					iPos += iSearchLen;
					continue;
				}
			}

			bRet = true;
			m_sStr.erase(iPos, iSearchLen);

			if (iReplaceLen) {
				m_sStr.insert(iPos, sReplace);
				iPos += iReplaceLen;
			}
		}
	}

	return bRet;
}

void cstring::TrimLeft(const char *sDelim)
{
	char ch;

	if (!sDelim)
		return;

	cstring csDelim(sDelim);

	while (Length() > 0) {
		ch = m_sStr[0];

		if (!ch || csDelim.find(ch) < 0)
			break;

		m_sStr.erase(0, 1);
	}
}
void cstring::TrimRight(const char *sDelim)
{
	const char *s = c_str();
	char		ch;

	if (!sDelim)
		return;

	cstring csDelim(sDelim);

	for (int iPos = Length() - 1; iPos >= 0; iPos--) {
		ch = s[iPos];

		if (!ch || csDelim.find(ch) < 0)
			break;

		m_sStr.erase(iPos, 1);
	}
}

void cstring::Trim(const char *sDelim)
{
	TrimLeft(sDelim);
	TrimRight(sDelim);
}

cstring cstring::Tokenize(int &iPos, const char *sDelim)
{
	cstring str;

	if (iPos >= 0 && iPos < (int)Length()) {
		const char *s = c_str() + iPos;

		if (sDelim) { // tokenize by deliminator
			cstring __sDelim(sDelim);

			// trim deliminator
			while (*s && (__sDelim.find(*s) >= 0)) {
				iPos++;
				s++;
			}

			// gets
			while (*s && (__sDelim.find(*s) < 0)) {
				str += *s;
				iPos++;
				s++;
			}
		} else { // tokenize by lexer
			static cstring __sDelim(" \t\r\n");

			// pass through to first char
			while (*s && (__sDelim.find(*s) >= 0)) {
				iPos++;
				s++;
			}

			{
				// tokenize
				char ch = *s;
				s++;

				if (ch) {
					if (ch == '\"') { // string
						bool bFirst	 = true;
						bool bEscape = false;

						while (ch) {
							str += ch;

							if (!bFirst && !bEscape && ch == '\"')
								break;

							bEscape = (!bEscape && ch == '\\'); // "\\" is an escaped backslash
							bFirst	= false;
							ch		= *s;
							s++;
						}
					} else if (isalpha(ch) || isdigit(ch) || ch == '.' || ch == '_') { // variable or number
						while (isalpha(ch) || isdigit(ch) || ch == '.' || ch == '_') {
							str += ch;
							ch = *s;
							s++;
						}
					} else { // and etc... (single charactor)
						str += ch;
					}

					iPos += str.size();
				}
			}
		}
	}

	if (!str.size())
		iPos = -1;

	return str;
}

static bool __SearchBracket(const char *sSearch, int &iPos, const char *sEnd = NULL)
{
	bool bString = sEnd ? (strcmp(sEnd, "\"") == 0) : false;
	int	 iLen	 = sEnd ? strlen(sEnd) : 0;

	for (;; iPos++) {
		switch (sSearch[iPos]) {
		case '\0':
			return false;

		case '(':
			if (bString)
				break;

			iPos++;

			if (!__SearchBracket(sSearch, iPos, ")"))
				return false;

			if (!sEnd)
				return true; // matched the first bracket

			break; // nested bracket is passed

		case '{':
			if (bString)
				break;

			iPos++;

			if (!__SearchBracket(sSearch, iPos, "}"))
				return false;

			if (!sEnd)
				return true;

			break;

		case '[':
			if (bString)
				break;

			iPos++;

			if (!__SearchBracket(sSearch, iPos, "]"))
				return false;

			if (!sEnd)
				return true;

			break;

		case '\"':
			if (bString)
				return true;

			iPos++;

			if (!__SearchBracket(sSearch, iPos, "\""))
				return false;

			if (!sEnd)
				return true;

			break;

		case '\\':
			if (bString) {
				iPos++;

				if (!sSearch[iPos])
					return false;
			}

			break;

		default:
			if (sEnd && !bString && !strncmp(&sSearch[iPos], sEnd, iLen))
				return true;

			break;
		}
	}

	return false;
}

int cstring::SearchBraket(int iPos)
{
	if (iPos >= 0 && iPos < (int)Length()) {
		if (__SearchBracket(c_str(), iPos)) {
			return iPos;
		}
	}

	return -1;
}

size_t cstring::Length(void) const
{
	return strlen(c_str());
}

int cstring::RetrieveTag(const char **sTagList, int iTagSize)
{
	for (int i = 0; iTagSize ? (i < iTagSize) : (sTagList[i] != NULL); i++) {
		if (m_sStr == sTagList[i])
			return i;
	}

	return -1;
}

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmissing-format-attribute"
void cstring::Format(const char *sFormat, ...)
{
	if (sFormat) {
		int		iLen = 0;
		va_list vaArgs;
		va_start(vaArgs, sFormat);
		{
			// get size only
			va_list vaCopy;
			va_copy(vaCopy, vaArgs);
			iLen = std::vsnprintf(NULL, 0, sFormat, vaCopy);
			va_end(vaCopy);
		}

		if (iLen < 0) { // format error : keep the current string
			va_end(vaArgs);
			return;
		}

		{
			char *pBuff = new char[iLen + 1];
			pBuff[0]	= '\0';
			std::vsnprintf(pBuff, iLen + 1, sFormat, vaArgs);
			va_end(vaArgs);
			{
				// write to string
				m_sStr = pBuff;
			}
			delete[] pBuff;
		}
	}
}

void cstring::AppendFormat(const char *sFormat, ...)
{
	if (sFormat) {
		int		iLen = 0;
		va_list vaArgs;
		va_start(vaArgs, sFormat);
		{
			// get size only
			va_list vaCopy;
			va_copy(vaCopy, vaArgs);
			iLen = std::vsnprintf(NULL, 0, sFormat, vaCopy);
			va_end(vaCopy);
		}

		if (iLen < 0) { // format error : keep the current string
			va_end(vaArgs);
			return;
		}

		{
			char *pBuff = new char[iLen + 1];
			pBuff[0]	= '\0';
			std::vsnprintf(pBuff, iLen + 1, sFormat, vaArgs);
			va_end(vaArgs);
			{
				// write to string
				m_sStr += pBuff;
			}
			delete[] pBuff;
		}
	}
}
#pragma GCC diagnostic pop

void cstring::Set(const char *sStr)
{
	if (sStr)
		m_sStr = sStr;
	else
		m_sStr.clear();
}

void cstring::Append(const char *sStr)
{
	if (sStr)
		m_sStr += sStr;
}

void cstring::Append(char ch)
{
	if (ch)
		m_sStr += ch;
}

#ifndef UNUSE_CSTRING_ICONV
void cstring::Append(const wchar_t *sStr)
{
	if (sStr)
		Append(sStr, wcslen(sStr));
}

void cstring::Append(const wchar_t *sStr, size_t size)
{
	if (sStr && size) {
		iconv_t it = iconv_open("UTF-8", "WCHAR_T");

		if (it == (iconv_t)(-1))
			return;

		char *in_s = (char *)sStr;
		char  dst_s[4096];
		size *= sizeof(wchar_t);

		while (size) {
			char  *out_s	= dst_s;
			size_t out_size = 4096;
			size_t res		= iconv(it, &in_s, &size, &out_s, &out_size);
			m_sStr.append(dst_s, 4096 - out_size);

			if (res == (size_t)-1 && errno != E2BIG) {
				if (errno == EILSEQ && size >= sizeof(wchar_t)) { // skip an invalid character
					in_s += sizeof(wchar_t);
					size -= sizeof(wchar_t);
				} else
					break; // incomplete sequence at the end, etc.
			}
		}

		iconv_close(it);
	}
}
#endif

int cstring::CheckFileExtension(const char **sExtList)
{
	if (sExtList) {
		cstring sExt = m_sStr;

		if (sExt.CutFront(".", true) && sExt.size() > 0) {
			static const char *sDelim = " ,;";
			sExt.MakeLower();

			for (int i = 0; sExtList[i]; i++) {
				int		iPos = 0;
				cstring sExtCmp(sExtList[i]);

				while (iPos >= 0) {
					cstring sExt2 = sExtCmp.Tokenize(iPos, sDelim);

					if (iPos >= 0 && sExt == sExt2) {
						return i;
					}
				}
			}
		}
	}

	return -1;
}

static const char *__sEnvDelim = "@";
#ifdef WIN32
static const char *__sEnvFileName = "testdrive.ini";

static bool		   __GetEnvString(cstring sKey, cstring &sAppName, cstring &sKeyName, cstring &sEnvPath)
{
	int iPos = 0;
	sKeyName = sKey.Tokenize(iPos, __sEnvDelim);
	if (iPos > 0) {
		sAppName = sKey.Tokenize(iPos, __sEnvDelim);
		if (iPos > 0) {
			sEnvPath = sKey.Tokenize(iPos, __sEnvDelim);
		}
	}

	if (sEnvPath.IsEmpty()) {
		if (!sEnvPath.GetEnvironment("TESTDRIVE_DIR"))
			return false;
		sEnvPath.Append(__sEnvFileName);
	} else {
		// change to absolute path
		sEnvPath.MakeFullPath();
	}

	if (sKeyName.IsEmpty() || sAppName.IsEmpty())
		return false;

	return true;
}

static string GetGlobalEnvironmentVariable(const char *sName)
{
	string sRet;
	if (sName) {
		HKEY key = NULL;
		if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Environment", 0, KEY_READ, &key) == ERROR_SUCCESS) {
			std::wstring wName = __Utf8ToWide(sName);
			DWORD		type, cbData = 0; // size in bytes

			if ((RegGetValueW(key, NULL, wName.c_str(), RRF_RT_REG_SZ, &type, NULL, &cbData) == ERROR_SUCCESS) && cbData > 0) {
				std::vector<wchar_t> buf(cbData / sizeof(wchar_t) + 1, L'\0');
				LSTATUS				 res;

				for (;;) {
					cbData = (DWORD)((buf.size() - 1) * sizeof(wchar_t));
					res	   = RegGetValueW(key, NULL, wName.c_str(), RRF_RT_REG_SZ, &type, buf.data(), &cbData);

					if (res != ERROR_MORE_DATA || buf.size() > 0x100000)
						break;

					buf.assign(buf.size() * 2, L'\0'); // expanded string can be longer than the reported size
				}

				if (res == ERROR_SUCCESS) {
					buf.back() = L'\0';
					sRet	   = __WideToUtf8(buf.data());
				}
			}
			RegCloseKey(key);
		}
	}
	return sRet;
}
#endif

bool cstring::GetEnvironment(const char *sKey, bool bGlobal)
{
	if (sKey) {
		if (strstr(sKey, __sEnvDelim)) { // ex) "KEY@APP[@file]"
#ifdef WIN32
			bool bRet = true;
			// in testdrive.ini
			m_sStr.clear();
			cstring sAppName, sKeyName, sEnvPath;

			if (!__GetEnvString(sKey, sAppName, sKeyName, sEnvPath))
				return false;

			{
				std::vector<wchar_t> sData(1024 * 64, L'\0');

				if (GetPrivateProfileStringW(
						__Utf8ToWide(sAppName).c_str(), __Utf8ToWide(sKeyName).c_str(), NULL, sData.data(), (DWORD)sData.size(),
						__Utf8ToWide(sEnvPath).c_str()))
					m_sStr = __WideToUtf8(sData.data());
				else
					bRet = false;
			}
			return bRet;
#else
			return false;
#endif
		} else {
#ifdef WIN32
			if (bGlobal) {
				m_sStr = GetGlobalEnvironmentVariable(sKey);
				return !IsEmpty();
			} else
#endif
			{
#ifdef WIN32
				const wchar_t *sEnv = _wgetenv(__Utf8ToWide(sKey).c_str());

				if (sEnv) {
					m_sStr = __WideToUtf8(sEnv);
					return true;
				} else {
					m_sStr.clear();
				}
#else
				char *sEnv = getenv(sKey);

				if (sEnv) {
					m_sStr = sEnv;
					return true;
				} else {
					m_sStr.clear();
				}
#endif
			}
		}
	}

	return false;
}

#ifdef WIN32
static void setenv(const char *sKey, const char *sData, int replace)
{
	std::wstring sEnv = __Utf8ToWide(sKey);
	sEnv += L'=';
	sEnv += __Utf8ToWide(sData);
	_wputenv(sEnv.c_str());
}

static void SetGlobalEnvironmentVariable(const char *sName, const char *sValue)
{
	if (!sName)
		return;

	HKEY key = NULL;
	if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Environment", 0, KEY_READ | KEY_WRITE, &key) != ERROR_SUCCESS)
		return;

	std::wstring wName	 = __Utf8ToWide(sName);
	BOOL		 bUpdate = FALSE;
	if (!sValue) {
		if (RegDeleteValueW(key, wName.c_str()) == ERROR_SUCCESS)
			bUpdate = TRUE;
		SetEnvironmentVariableW(wName.c_str(), NULL);
	} else {
		cstring sNew(sValue);
		if (sNew.Compare(GetGlobalEnvironmentVariable(sName).c_str()) != 0) {
			std::wstring wValue = __Utf8ToWide(sValue);
			DWORD		 cbData = static_cast<DWORD>((wValue.size() + 1) * sizeof(wchar_t)); // size in bytes, with null terminator
			DWORD		 dwType = REG_SZ, dwOldType = 0;

			// keep the type of an existing REG_EXPAND_SZ value
			if (RegQueryValueExW(key, wName.c_str(), NULL, &dwOldType, NULL, NULL) == ERROR_SUCCESS && dwOldType == REG_EXPAND_SZ)
				dwType = REG_EXPAND_SZ;

			if (RegSetValueExW(key, wName.c_str(), 0, dwType, reinterpret_cast<const BYTE *>(wValue.c_str()), cbData) == ERROR_SUCCESS) {
				SetEnvironmentVariableW(wName.c_str(), wValue.c_str());
				bUpdate = TRUE;
			}
		}
	}

	RegCloseKey(key);

	if (bUpdate) {
		DWORD_PTR dwRes = 0;
		SendMessageTimeoutW(HWND_BROADCAST, WM_SETTINGCHANGE, 0, reinterpret_cast<LPARAM>(L"Environment"), SMTO_ABORTIFHUNG, 5000, &dwRes);
	}
}
#endif

void cstring::SetEnvironment(const char *sKey, bool bGlobal)
{
	if (sKey) {
		if (strstr(sKey, __sEnvDelim)) { // ex) "KEY@APP[@file]"
#ifdef WIN32
			// in testdrive.ini
			cstring sAppName, sKeyName, sEnvPath;

			if (!__GetEnvString(sKey, sAppName, sKeyName, sEnvPath))
				return;

			WritePrivateProfileStringW(
				__Utf8ToWide(sAppName).c_str(), __Utf8ToWide(sKeyName).c_str(), __Utf8ToWide(m_sStr.c_str()).c_str(),
				__Utf8ToWide(sEnvPath).c_str());
#endif
		} else {
#ifdef WIN32
			if (bGlobal)
				SetGlobalEnvironmentVariable(sKey, m_sStr.c_str());
			else
#endif
				setenv(sKey, m_sStr.c_str(), 1);
		}
	}
}

void cstring::DispatchEnvironment(void)
{
	int iPos = 0;
	while ((iPos = find("$(", iPos)) >= 0) {
		int iEndPos = find(")", iPos + 2);
		int iLength = iEndPos - iPos - 2;

		if (iEndPos > 0) {
			cstring s(m_sStr.substr(iPos + 2, iLength)), sEnv;
			s.Trim(" \t\r\n");
			if (sEnv.GetEnvironment(s)) {
				erase(iPos, iLength + 3);
				insert(iPos, sEnv);
				iPos += (int)sEnv.Length();
			} else {
				iPos = iEndPos + 1;
			}
		} else
			break;
	}
}

static bool is_utf8(const char *string)
{
	if (!string)
		return true;

	const unsigned char *bytes = (const unsigned char *)string;
	int					 num;

	while (*bytes != 0x00) {
		if ((*bytes & 0x80) == 0x00) {
			// U+0000 to U+007F
			num = 1;
		} else if ((*bytes & 0xE0) == 0xC0) {
			// U+0080 to U+07FF
			num = 2;
		} else if ((*bytes & 0xF0) == 0xE0) {
			// U+0800 to U+FFFF
			num = 3;
		} else if ((*bytes & 0xF8) == 0xF0) {
			// U+10000 to U+10FFFF
			num = 4;
		} else
			return false;

		bytes += 1;

		for (int i = 1; i < num; ++i) {
			if ((*bytes & 0xC0) != 0x80)
				return false;

			bytes += 1;
		}
	}

	return true;
}

bool cstring::ChangeCharset(const char *szSrcCharset, const char *szDstCharset)
{
#ifndef UNUSE_CSTRING_ICONV
	iconv_t it = iconv_open(szDstCharset, szSrcCharset);

	if (it != (iconv_t)(-1)) {
		size_t nSrcStrLen = Length();
		size_t nDstStrLen = nSrcStrLen * 2 + 16;
		char  *sInput	  = (char *)m_sStr.c_str();
		char  *sOut		  = new char[nDstStrLen];
		string sResult;

		while (nSrcStrLen) {
			char  *sOutput	 = sOut;
			size_t sOut_size = nDstStrLen;
			size_t res		 = iconv(it, &sInput, &nSrcStrLen, &sOutput, &sOut_size);
			sResult.append(sOut, nDstStrLen - sOut_size);

			if (res == (size_t)-1 && errno != E2BIG) {
				if (errno == EILSEQ && nSrcStrLen) { // skip an invalid byte
					sInput++;
					nSrcStrLen--;
				} else
					break; // incomplete sequence at the end, etc.
			}
		}
		m_sStr = sResult;

		iconv_close(it);
		delete[] sOut;
		return true;
	}
#endif
	return false;
}

bool cstring::ChangeCharsetToUTF8(void)
{
#ifndef UNUSE_CSTRING_ICONV
	if (is_utf8(m_sStr.c_str()))
		return true;

	return ChangeCharset("EUC-KR", "UTF-8//IGNORE");
#else
	return false;
#endif
}

bool cstring::ChangeCharsetToANSI(void)
{
#ifndef UNUSE_CSTRING_ICONV
	if (!is_utf8(m_sStr.c_str()))
		return true;

	return ChangeCharset("UTF-8", "EUC-KR//IGNORE");
#else
	return false;
#endif
}
