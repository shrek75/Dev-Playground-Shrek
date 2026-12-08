#pragma once

#include <string>
#include <time.h>

// 단일 헤더파일로 한번 만들어 보겠음.
/*
	new-delete 메모리 추적기
*/

namespace Shrek
{
	//new할시 필요한 정보를 저장하기 위한 구조체
	struct ALLOC_INFO
	{
		void* _ptr;
		int _size;
		char _fileName[128];
		int _line;
		bool _isArray;
	};

	//프로그램 종료시, 로그 자동저장을 위해 class로 구현한다.
	class DynamicMemoryTracker
	{
	public:
		DynamicMemoryTracker();
		~DynamicMemoryTracker();
		void NewMemoryAlloc(void* ptr, int size, const char* fileName, int line, bool isArray);
		void DeleteMemoryCheck(void* ptr, bool isArray);

	private :
		//allocInfo를 저장하기 위한 배열. linkedlist로 구현해도 되지만, 간단하게..
		ALLOC_INFO _allocInfo[1024]{};
		int _allocCount = 0;
		char _log[2048][160]{};
		int _logCount = 0;
	};

	inline DynamicMemoryTracker::DynamicMemoryTracker()
	{
		
	}

	inline DynamicMemoryTracker::~DynamicMemoryTracker()
	{
		//할당정보에 남아있는 것들을 모두 로그에 기록한다.
		for (int i = 0; i < _allocCount; i++)
		{
			sprintf_s(_log[_logCount++], "[%10s] [%16x] [%8d] %s : %d",
				"LEAK",
				_allocInfo[i]._ptr,
				_allocInfo[i]._size,
				_allocInfo[i]._fileName,
				_allocInfo[i]._line);
		}

		//파일로 저장한다. 파일이름 : Alloc_YYYYMMDD_HHMMSS.txt 
		time_t t = time(NULL);
		tm date;
		localtime_s(&date, &t);
		char fileName[] = "Alloc_YYYYMMDD_HHMMSS.txt";

		sprintf_s(fileName, "Alloc_%04d%02d%02d_%02d%02d%02d.txt",
			date.tm_year + 1900,
			date.tm_mon + 1,
			date.tm_mday,
			date.tm_hour,
			date.tm_min,
			date.tm_sec);

		FILE* fp = nullptr;
		fopen_s(&fp, fileName, "w");
		for (int i = 0; i < _logCount; i++)
		{
			fprintf(fp, "%s\n", _log[i]);
		}
		fclose(fp);
	}

	//new할 때마다 이 함수로 할당정보를 저장한다.
	inline void DynamicMemoryTracker::NewMemoryAlloc(void* ptr, int size, const char* fileName, int line, bool isArray)
	{
		//배열의 크기검사
		//경고창 띄우는법 몰라서 nullptr에 찔렀음.
		if (_allocCount >= 1024)
		{
			int* p = nullptr;
			*p = 0;
			return;
		}

		strcpy_s(_allocInfo[_allocCount]._fileName, fileName);
		_allocInfo[_allocCount]._ptr = ptr;
		_allocInfo[_allocCount]._size = size;
		_allocInfo[_allocCount]._line = line;
		_allocInfo[_allocCount]._isArray = isArray;
		_allocCount++;
	}

	inline void DynamicMemoryTracker::DeleteMemoryCheck(void* ptr, bool isArray)
	{
		//할당정보를 찾아서 올바른 delete인지 확인하고, 결과를 기록하고, 할당정보를 삭제한다.
		for (int i = 0; i < _allocCount; i++)
		{
			//올바른 해제라면
			if (_allocInfo[i]._ptr == ptr)
			{
				//해제한다.
				free(ptr);

				//할당정보 삭제
				_allocInfo[i]._ptr = _allocInfo[_allocCount - 1]._ptr;
				_allocInfo[i]._size = _allocInfo[_allocCount - 1]._size;
				strcpy_s(_allocInfo[i]._fileName, _allocInfo[_allocCount - 1]._fileName);
				_allocInfo[i]._line = _allocInfo[_allocCount - 1]._line;
				_allocInfo[i]._isArray = _allocInfo[_allocCount - 1]._isArray;
				_allocCount--;
				return;
			}
		}

		//해제가 올바르지 않다면 로그에 기록한다.
		for (int i = 0; i < _allocCount; i++)
		{
			//delete[] / delete 실수인지 확인 
			if (_allocInfo[i]._ptr == (char*)ptr - 4 || _allocInfo[i]._ptr == (char*)ptr + 4)
			{
				//로그기록
				sprintf_s(_log[_logCount++], "[%10s] [%16x] [%8d] %s : %d",
					"ARRAY",
					_allocInfo[i]._ptr,
					_allocInfo[i]._size,
					_allocInfo[i]._fileName,
					_allocInfo[i]._line);

				return;
			}
			
		}

		//할당되지 않은 포인터를 해제하려고한다면.
		sprintf_s(_log[_logCount++], "[%10s] [%16x]",
			"NOALLOC",
			ptr);
		return;

	}



	//전역 static 객체 선언
	static DynamicMemoryTracker dmt;


}

//new 연산자 오버로딩
void* operator new(size_t size, const char* fileName, int line)
{
	void* ptr = malloc(size);
	Shrek::dmt.NewMemoryAlloc(ptr, size, fileName, line, false);
	return ptr;
}

void* operator new[](size_t size, const char* fileName, int line)
{
	void* ptr = malloc(size);
	Shrek::dmt.NewMemoryAlloc(ptr, size, fileName, line, true);
	return ptr;
}

//delete 연산자 오버로딩
void operator delete(void* ptr)
{
	Shrek::dmt.DeleteMemoryCheck(ptr, false);
	free(ptr);
}

void operator delete[](void* ptr)
{
	Shrek::dmt.DeleteMemoryCheck(ptr, true);
	free(ptr);
}

//이 헤더파일을 포함하면 모든 기본 new를 -> 인자를 2개받는 new로 대체한다. (파일명, 줄번호)
#define new new(__FILE__, __LINE__)


