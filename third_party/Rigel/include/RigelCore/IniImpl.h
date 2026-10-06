#pragma once
#include <string.h>
#include <stdio.h>
#include <assert.h>



#define DEF_PROFILE_NUM_LEN		64 // numeric string length, could be quite long for binary format
#define DEF_PROFILE_THRESHOLD	512 // temporary string length
#define DEF_PROFILE_DELIMITER	L"," // default string delimiter
#define DEF_PROFILE_TESTSTRING	L"{63788286-AE30-4D6B-95DF-3B451C1C79F9}" // Uuid for internal use



namespace rg
{
	static const int BASE_BINARY = 2;
	static const int BASE_OCTAL = 8;
	static const int BASE_DECIMAL = 10;
	static const int BASE_HEXADECIMAL = 16;


	// struct used to be passed to __KeyPairProc as a LPVOID parameter
	struct STR_LIMIT
	{
		LPWSTR lpTarget;
		DWORD dwRemain;
		DWORD dwTotalCopied;
	};

	typedef BOOL(CALLBACK *SUBSTRPROC)(LPCWSTR, LPVOID);

	// Parse a "double null terminated string", pass each sub string to a user-defined
	// callback function
	static BOOL ParseDNTString(LPCWSTR lpString, SUBSTRPROC lpFnStrProc, LPVOID lpParam)
	{
		if (lpString == NULL || lpFnStrProc == NULL)
			return FALSE;

		LPCWSTR p = lpString;
		DWORD dwLen = (DWORD)wcslen(p);

		while (dwLen > 0)
		{
			if (!lpFnStrProc(p, lpParam))
				return FALSE;

			p = &p[dwLen + 1];
			dwLen = (DWORD)wcslen(p);
		}
		return TRUE;
	}

	inline LPWSTR __StrDupEx(LPCWSTR lpStart, LPCWSTR lpEnd)
	{
		const DWORD LEN = (DWORD)(lpEnd - lpStart);
		//const DWORD LEN = (DWORD)(((DWORD)lpEnd - (DWORD)lpStart) / sizeof(wchar_t));
		LPWSTR psz = new wchar_t[LEN + 1];
		wcsncpy_s(psz, LEN + 1, lpStart, LEN);
		psz[LEN] = L'\0';
		return psz; // !!! Requires the caller to free this memory !!!
	}


	inline BOOL __TrimString(LPWSTR lpString)
	{
		if (lpString == NULL)
			return FALSE;

		BOOL bTrimmed = FALSE;
		int nLen = (DWORD)wcslen(lpString);

		// '\n' and '\r' are actually not possible in this case, but anyway...

		// Trim right side
		while (nLen >= 0
			&& (lpString[nLen - 1] == L' '
				|| lpString[nLen - 1] == L'\t'
				|| lpString[nLen - 1] == L'\r'
				|| lpString[nLen - 1] == L'\n'))
		{
			lpString[--nLen] = L'\0';
			bTrimmed = TRUE;
		}

		// Trim left side
		LPCWSTR p = lpString;
		while (*p == L' '
			|| *p == L'\t'
			|| *p == L'\r'
			|| *p == L'\n')
		{
			p = &p[1];
			bTrimmed = TRUE;
		}

		if (p != lpString)
		{
			LPWSTR psz = _wcsdup(p);
			wcscpy_s(lpString, wcslen(lpString), psz);
			delete[] psz;
		}

		return bTrimmed;
	}



	//------------------------------------------------------------
	// Check for Whether a String Representing TRUE or FALSE
	//------------------------------------------------------------
	static bool StringToBool(LPCWSTR lpString, bool bDefault)
	{
		// Default: empty string
		// TRUE: "true", "yes", non-zero decimal numner
		// FALSE: all other cases
		if (lpString == NULL || *lpString == L'\0')
			return bDefault;

		return (_wcsicmp(lpString, L"true") == 0
			|| _wcsicmp(lpString, L"yes") == 0
			|| wcstol(lpString, NULL, BASE_DECIMAL) != 0);
	}

	///////////////////////////////////////////////////////////////////////////////////
	//// Helper Functions
	///////////////////////////////////////////////////////////////////////////////////

	// Get a profile string value, return a heap pointer so we do not have to worry
	// about the buffer size, however, this function requires the caller to manually
	// free the memory.
	// This function is the back-bone of all "Getxxx" functions of this class.
	LPWSTR __GetStringDynamic(LPCWSTR lpSection, LPCWSTR lpKey, LPCWSTR lpDefault, LPCWSTR pathName) 
	{
		wchar_t* psz = NULL;
		if (lpSection == NULL || lpKey == NULL)
		{
			// Invalid section or key name, just return the default string
			if (lpDefault == NULL)
			{
				// Empty string
				psz = new wchar_t[1];
				*psz = L'\0';
			}
			else
			{
				psz = new wchar_t[wcslen(lpDefault) + 1];
				wcscpy_s(psz, wcslen(lpDefault) + 1, lpDefault);
			}

			return psz;
		}

		// Keep enlarging the buffer size until being certain on that the string we
		// retrieved was original(not truncated).
		DWORD dwLen = DEF_PROFILE_THRESHOLD;
		psz = new wchar_t[dwLen + 1];
		DWORD dwCopied = ::GetPrivateProfileString(lpSection, lpKey, lpDefault == NULL ? L"" : lpDefault, psz, dwLen, pathName);
		while (dwCopied + 1 >= dwLen)
		{
			dwLen += DEF_PROFILE_THRESHOLD;
			delete[] psz;
			psz = new wchar_t[dwLen + 1];
			dwCopied = ::GetPrivateProfileString(lpSection, lpKey, lpDefault == NULL ? L"" : lpDefault, psz, dwLen, pathName);
		}

		return psz; // !!! Requires the caller to free this memory !!!
	}

	//// Split a string usinf a particular delimiter, split result are copied into lpBuffer
	//// in the "double null terminated string" format as the following figure shows:
	//// xxx\0xxxx\0xx\0xxx\0\0
	////
	//// For example, if the delimiter is ",", then string "ab,cd,e" will be
	//// splitted into "ab\0cd\0e\0\0", this string format can be parsed into an array
	//// of sub strings easily using user defined functions or SfxParseStringArray.
	DWORD __StringSplit(LPCWSTR lpString, LPWSTR lpBuffer, DWORD dwBufSize, LPCWSTR lpDelimiter, BOOL bTrimString)
	{
		if (lpString == NULL || lpBuffer == NULL || dwBufSize == 0)
			return 0;

		*lpBuffer = L'\0';
		if (*lpString == L'\0')
		{
			// 빈 문자열일 때도 DNT 구조를 위해 \0\0를 시도합니다.
			if (dwBufSize >= 2) {
				lpBuffer[0] = L'\0';
				lpBuffer[1] = L'\0';
				return 2;
			}
			return 0;
		}

		LPWSTR pszDel = (lpDelimiter == NULL) ? _wcsdup(DEF_PROFILE_DELIMITER) : _wcsdup(lpDelimiter);
		const DWORD DEL_LEN = (DWORD)wcslen(pszDel);

		DWORD dwTotalCopied = 0;
		LPCWSTR lpPos = lpString;
		LPCWSTR lpEnd = wcsstr(lpPos, pszDel);

		while (true)
		{
			LPWSTR pszSeg = (lpEnd != NULL) ? __StrDupEx(lpPos, lpEnd) : _wcsdup(lpPos);
			if (bTrimString)
				__TrimString(pszSeg);

			const DWORD SEG_LEN = (DWORD)wcslen(pszSeg);

			// 남은 공간 확인 (최소 현재 세그먼트 + \0 하나는 들어갈 공간이 있어야 함)
			if (dwTotalCopied < dwBufSize)
			{
				DWORD dwRemain = dwBufSize - dwTotalCopied;
				DWORD dwCopyLen = (std::min)(SEG_LEN, dwRemain - 1);

				// 문자열 복사
				wcsncpy_s(lpBuffer + dwTotalCopied, dwRemain, pszSeg, dwCopyLen);
				dwTotalCopied += dwCopyLen;

				// 세그먼트 끝에 \0 삽입
				if (dwTotalCopied < dwBufSize)
				{
					lpBuffer[dwTotalCopied] = L'\0';
					dwTotalCopied++;
				}
			}

			free(pszSeg);

			if (lpEnd == NULL) break;

			lpPos = lpEnd + DEL_LEN;
			lpEnd = wcsstr(lpPos, pszDel);
		}

		// --- [중요] Double Null-Terminator 보장 로직 ---
		// 마지막 세그먼트 뒤에 \0이 하나 더 있어야 ParseDNTString이 멈춥니다.
		if (dwTotalCopied < dwBufSize)
		{
			lpBuffer[dwTotalCopied] = L'\0';
			dwTotalCopied++;
		}
		// ----------------------------------------------

		free(pszDel);
		return dwTotalCopied; // 총 사용된 버퍼 크기(더블 널 포함) 반환
	}



	// Callback function used to compare elements inside of a 
	// "double null terminated string" with a given string. Useful for
	// searching in the section names list.
	BOOL CALLBACK __SubStrCompare(LPCWSTR lpString1, LPVOID lpParam)
	{
		assert(lpString1 != NULL);
		LPCWSTR lpString2 = (LPCWSTR)lpParam;
		assert(lpString2 != NULL);
		// if two string matches, return zero to stop the parsing
		return _wcsicmp(lpString1, lpString2) != 0;
	}

	// Callback function used to process a key-pair, it extracts the
	// key name from the key-pair string
	BOOL CALLBACK __KeyPairProc(LPCWSTR lpString, LPVOID lpParam)
	{
		STR_LIMIT* psl = (STR_LIMIT*)lpParam;
		if (lpString == NULL || psl == NULL)
			return FALSE;

		LPCWSTR p = wcschr(lpString, L'=');
		if (p == NULL || p == lpString)
			return TRUE;

		// extract the sub-string on left side of the '='
		LPWSTR psz = new wchar_t[wcslen(lpString) + 1];
		int i = 0;
		for (i = 0; &lpString[i] < p; i++)
			psz[i] = lpString[i];
		psz[i] = L'\0';

		// trim
		__TrimString(psz);
		DWORD dwNameLen = (DWORD)wcslen(psz);
		DWORD dwCopyLen = 0;

		//copy to the buffer
		if (psl->lpTarget != NULL)
		{
			dwCopyLen = (psl->dwRemain > 1) ? (std::min)(dwNameLen, psl->dwRemain - 1) : 0;
			wcsncpy_s(psl->lpTarget, dwCopyLen + 1, psz, dwCopyLen);
			psl->lpTarget[dwCopyLen] = L'\0';
			psl->lpTarget = &(psl->lpTarget[dwCopyLen + 1]);
			psl->dwRemain -= dwCopyLen + 1;
		}
		else
		{
			dwCopyLen = dwNameLen;
		}

		delete[] psz;
		psl->dwTotalCopied += dwCopyLen + 1;
		return TRUE;
	}

	// Callback function used to add elements that are extracted from a 
	// "double null terminated string" to an MFC CStringArray.
	BOOL CALLBACK __SubStrAdd(LPCWSTR lpString, LPVOID lpParam)
	{
		std::vector<String>* pArray = (std::vector<String>*)lpParam;
		if (pArray == NULL || lpString == NULL)
			return FALSE;

		pArray->push_back(lpString);
		return TRUE;
	}

	// Convert an integer into binary string format
	void __ToBinaryString(UINT nNumber, LPWSTR lpBuffer, DWORD dwBufSize)
	{
		if (dwBufSize == 0)
			return;

		DWORD dwIndex = 0;
		do
		{
			lpBuffer[dwIndex++] = (nNumber % 2) ? L'1' : L'0';
			nNumber /= 2;
		} while (nNumber > 0 && dwIndex < dwBufSize);

		lpBuffer[dwIndex] = L'\0';
		_wcsrev(lpBuffer);
	}

	// Make sure the base will be expected value
	int __ValidateBase(int nBase)
	{
		switch (nBase)
		{
		case BASE_BINARY:
		case BASE_OCTAL:
		case BASE_HEXADECIMAL:
			break;

		default:
			nBase = BASE_DECIMAL;
		}

		return nBase;
	}



	// Convert an unsigned integer into string representation, based on its base
	void __UIntToString(UINT nNumber, LPWSTR lpBuffer, int nBase)
	{
		switch (nBase)
		{
		case BASE_BINARY:
			__ToBinaryString(nNumber, lpBuffer, DEF_PROFILE_NUM_LEN);
			break;

		case BASE_OCTAL:
			swprintf_s(lpBuffer, DEF_PROFILE_NUM_LEN + 1, L"%o", nNumber);
			break;

		case BASE_HEXADECIMAL:
			swprintf_s(lpBuffer, DEF_PROFILE_NUM_LEN + 1, L"%X", nNumber);
			break;

		default:
			swprintf_s(lpBuffer, DEF_PROFILE_NUM_LEN + 1, L"%u", nNumber);
			break;
		}
	}



	// Convert a signed integer into string representation, based on its base
	void __IntToString(int nNumber, LPWSTR lpBuffer, int nBase)
	{
		switch (nBase)
		{
		case BASE_BINARY:
		case BASE_OCTAL:
		case BASE_HEXADECIMAL:
			__UIntToString((UINT)nNumber, lpBuffer, nBase);
			break;

		default:
			swprintf_s(lpBuffer, DEF_PROFILE_NUM_LEN + 1, L"%d", nNumber);
			break;
		}
	}

	namespace detail
	{
		inline void Trim(std::wstring& s)
		{
			auto notSpace = [](wchar_t ch) { return !iswspace(ch); };

			s.erase(s.begin(),
				std::find_if(s.begin(), s.end(), notSpace));

			s.erase(
				std::find_if(s.rbegin(), s.rend(), notSpace).base(),
				s.end());
		}
	}

	DWORD __StringSplit2(
		LPCWSTR lpString,
		LPWSTR  lpBuffer,
		DWORD   dwBufSize,
		LPCWSTR lpDelimiter,
		BOOL    bTrimString)
	{
		// ---- 기본 방어 ----
		if (!lpString || !lpBuffer || dwBufSize == 0)
			return 0;

		lpBuffer[0] = L'\0';

		// ---- 입력 문자열 없음 ----
		if (*lpString == L'\0')
		{
			if (dwBufSize >= 2)
				lpBuffer[1] = L'\0';
			return 0;
		}

		std::wstring input(lpString);

		// delimiter 처리
		std::wstring delimiter;
		if (lpDelimiter && *lpDelimiter)
			delimiter = lpDelimiter;

		// ---- 내부에서 안전하게 MULTI_SZ 생성 ----
		std::vector<wchar_t> multi;

		// delimiter 비어 있으면 전체 문자열 하나
		if (delimiter.empty())
		{
			multi.insert(multi.end(), input.begin(), input.end());
			multi.push_back(L'\0');
			multi.push_back(L'\0');
		}
		else
		{
			size_t pos = 0;
			while (pos <= input.size())
			{
				size_t next = input.find(delimiter, pos);

				std::wstring token;
				if (next == std::wstring::npos)
				{
					token = input.substr(pos);
					pos = input.size() + 1;
				}
				else
				{
					token = input.substr(pos, next - pos);
					pos = next + delimiter.size();
				}

				if (bTrimString)
					detail::Trim(token);

				multi.insert(multi.end(), token.begin(), token.end());
				multi.push_back(L'\0');
			}
			multi.push_back(L'\0'); // MULTI_SZ 종료
		}

		// ---- lpBuffer로 안전 복사 ----
		DWORD totalLen = static_cast<DWORD>(multi.size()); // wchar_t 개수

		DWORD copyLen = (totalLen < dwBufSize)
			? totalLen
			: dwBufSize - 1;

		if (copyLen > 0)
			memcpy(lpBuffer, multi.data(), copyLen * sizeof(wchar_t));

		// 반드시 이중 NULL 종료 보장
		if (copyLen < dwBufSize)
			lpBuffer[copyLen] = L'\0';
		if (copyLen + 1 < dwBufSize)
			lpBuffer[copyLen + 1] = L'\0';

		return copyLen;
	}



	ulong getArray(LPCWSTR pszPathName, LPCWSTR lpSection, LPCWSTR lpKey, LPWSTR lpBuffer, ulong dwBufSize, LPCWSTR lpDelimiter = nullptr, bool bTrimString = true)
	{
		if (lpBuffer != NULL)
			*lpBuffer = L'\0';

		if (lpSection == NULL || lpKey == NULL)
			return 0;

		LPWSTR psz = __GetStringDynamic(lpSection, lpKey, nullptr, pszPathName);

		ulong dwCopied = 0;

		if (*psz != L'\0')
		{
			if (lpBuffer == NULL)
			{
				// just calculate the required buffer size
				const ulong MAX_LEN = (ulong)wcslen(psz) + 2;
				LPWSTR p = new wchar_t[MAX_LEN + 1];
				dwCopied = __StringSplit(psz, p, MAX_LEN, lpDelimiter, bTrimString);
				delete[] p;
			}
			else
			{
				dwCopied = __StringSplit2(psz, lpBuffer, dwBufSize, lpDelimiter, bTrimString);
			}
		}

		delete[] psz;
		return dwCopied;
	}



	// Get a profile string value, if the buffer size is not large enough, the result
	// may be truncated.
	DWORD getString(LPCWSTR lpSection, LPCWSTR lpKey, LPWSTR lpBuffer, DWORD dwBufSize, LPCWSTR lpDefault, LPCWSTR pszPathName)
	{
		if (lpBuffer != NULL)
			*lpBuffer = L'\0';

		LPWSTR psz = __GetStringDynamic(lpSection, lpKey, lpDefault, pszPathName);
		DWORD dwLen = (DWORD)wcslen(psz);

		if (lpBuffer != NULL)
		{
			wcsncpy_s(lpBuffer, dwBufSize, psz, dwBufSize - 1);
			dwLen = (std::min)(dwLen, dwBufSize);
		}

		delete[] psz;
		return dwLen;
	}


	// Retrieve a list of key-lines(key-pairs) of the specified section
	DWORD getKeyLines(LPCWSTR lpSection, LPWSTR lpBuffer, DWORD dwBufSize, LPCWSTR pszPathName)
	{
		if (lpBuffer != NULL)
			*lpBuffer = L'\0';

		if (lpSection == NULL)
			return 0;

		if (lpBuffer == NULL)
		{
			// just calculate the required buffer size
			DWORD dwLen = DEF_PROFILE_THRESHOLD;
			LPWSTR psz = new wchar_t[dwLen + 1];
			DWORD dwCopied = ::GetPrivateProfileSection(lpSection, psz, dwLen, pszPathName);

			while (dwCopied + 2 >= dwLen)
			{
				dwLen += DEF_PROFILE_THRESHOLD;
				delete[] psz;
				psz = new wchar_t[dwLen + 1];
				dwCopied = ::GetPrivateProfileSection(lpSection, psz, dwLen, pszPathName);
			}

			delete[] psz;
			return dwCopied + 2;
		}
		else
		{
			return ::GetPrivateProfileSection(lpSection, lpBuffer, dwBufSize, pszPathName);
		}
	}

	// Retrieve a list of key names of the specified section
	DWORD getKeyNames(LPCWSTR lpSection, LPWSTR lpBuffer, DWORD dwBufSize, LPCWSTR pszPathName)
	{
		if (lpBuffer != NULL)
			*lpBuffer = L'\0';

		if (lpSection == NULL)
			return 0;

		STR_LIMIT sl;
		sl.lpTarget = lpBuffer;
		sl.dwRemain = dwBufSize;
		sl.dwTotalCopied = 0;

		const DWORD LEN = getKeyLines(lpSection, NULL, 0, pszPathName);
		if (LEN == 0)
			return 0;

		LPWSTR psz = new wchar_t[LEN + 1];
		getKeyLines(lpSection, psz, LEN, pszPathName);
		ParseDNTString(psz, __KeyPairProc, (LPVOID)(&sl));
		delete[] psz;
		if (lpBuffer != NULL)
			lpBuffer[sl.dwTotalCopied] = L'\0';
		return sl.dwTotalCopied;
	}




	// Get all section names from an ini file
	DWORD getSectionNames(LPWSTR lpBuffer, DWORD dwBufSize, LPCWSTR pszPathName)
	{
		if (lpBuffer == NULL)
		{
			// just calculate the required buffer size
			DWORD dwLen = DEF_PROFILE_THRESHOLD;
			LPWSTR psz = new wchar_t[dwLen + 1];
			DWORD dwCopied = ::GetPrivateProfileSectionNames(psz, dwLen, pszPathName);
			while (dwCopied + 2 >= dwLen)
			{
				dwLen += DEF_PROFILE_THRESHOLD;
				delete[] psz;
				psz = new wchar_t[dwLen + 1];
				dwCopied = ::GetPrivateProfileSectionNames(psz, dwLen, pszPathName);
			}

			delete[] psz;
			return dwCopied + 2;
		}
		else
		{
			return ::GetPrivateProfileSectionNames(lpBuffer, dwBufSize, pszPathName);
		}
	}



}
