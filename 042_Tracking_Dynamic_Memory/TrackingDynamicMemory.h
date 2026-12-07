#pragma once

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

	private :
		//allocInfo를 저장하기 위한 배열. linkedlist로 구현해도 되지만, 간단하게..
		ALLOC_INFO _allocInfo[1024]{};
		int _allocCount = 0;
	};

	inline DynamicMemoryTracker::DynamicMemoryTracker()
	{

	}

	inline DynamicMemoryTracker::~DynamicMemoryTracker()
	{}

	inline void NewMemoryAlloc(void* ptr, int size, const char* fileName, int line, bool isArray)
	{

	}



	//전역 static 객체 선언
	static DynamicMemoryTracker dmt;


}

//new 연산자 오버로딩
void* operator new(size_t size, const char* fileName, int line)
{
	
}

//이 헤더파일을 포함하면 모든 기본 new를 -> 인자를 2개받는 new로 대체한다. (파일명, 줄번호)
#define new new(__FILE__, __LINE__)


