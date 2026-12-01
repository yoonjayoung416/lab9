#pragma once
#include "student.h"
#include <memory>

namespace yjy2372032
{
    class studentPtr
    {
        student* sPtr;
    public:
        studentPtr(const student& s= student{"name",1234567,0})
        :sPtr{ new student{s} }
        {
            std::cout << "constructor\n"; //잘 생성되었는지 확인, 문법적 의미는 없음
        }
        ~studentPtr(){ delete sPtr; }
        studentPtr(const studentPtr& copy)
        {//복사생성자: memory delete 겹침을 방지
            std::cout << "copy constructor\n"; 
            sPtr = copy.sPtr ? new student{*copy.sPtr}: nullptr;
        }
        //이동생성자
        studentPtr(studentPtr&& move) noexcept //noexcept: 함수 외부로 예외를 던지지 않음을 명시
        {
            std::cout << "move constructor\n";
            sPtr = move.sPtr; //포인터에 저장된 주소값을 전달
            move.sPtr = nullptr; //기존 포인터가 아무것도 가리키지 않도록 설정
        }
        //복사할당연산자
        studentPtr& operator=(const studentPtr& copy)
        {
            std::cout << "copy operator=\n";
            if (this != &copy) //복사해올 값이 나 자신과 똑같지는 않은지 확인
            {
                delete sPtr;
                sPtr = copy.sPtr ? new student{*copy.sPtr}: nullptr;
            }
            return *this;
        }
        //이동할당연산자
        studentPtr& operator=(studentPtr&& move) noexcept
        {
            std::cout << "move operator=\n";
            if(this != &move) //나(this)와 같지 않은경우 실행
            {
                delete sPtr;
                sPtr = move.sPtr; 
                move.sPtr = nullptr; //deep copy대신 이동
            }
            return *this;
        }
        // print: 멤버변수가 가리키는 데이터가 있을 경우 표준스트림으로 출력, 없으면 no data (nullptr) 출력
        void print() const
        {
            if (sPtr)
                std::cout << *sPtr; //student.h에서 출력연산자 구현해놓음 name,id,score
            else //sPtr==nullptr
                std::cout << "no data(nullptr)\n";
        }
    };
}
