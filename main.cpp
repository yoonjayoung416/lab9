#include "studentPtr.h"
#include <memory> //smart ptr을 실행하기 위함

int main()
{
    using namespace yjy2372032;

    //원하는 값으로 클래스1Ptr형 객체1 생성, 출력
    studentPtr sp1{student{"kim", 1234567, 100}}; sp1.print();
   
    //클래스1Ptr형 객체1 값으로 클래스1Ptr형 객체2 생성, 출력 
    studentPtr sp2{sp1}; sp2.print();
   
    //클래스1Ptr형 객체2를 이동시켜 클래스1Ptr형 객체3 생성, 객체2와 객체3 출력
    studentPtr sp3{std::move(sp2)}; sp2.print(); sp3.print();
   
    //클래스1Ptr형 객체2에 클래스1Ptr형 객체3을 이동시켜 할당
    sp2 = std::move(sp3);
   
    //클래스1Ptr형 객체3에 객체2를 복사할당
    sp3 = sp2;

    studentPtr* dp{new studentPtr}; //dp라는 포인터 변수 만듦. 얘가 studentPtr을 가리킴.
    delete dp; 
    
    //클래스 1Ptr형을 가리키는 unique_ptr 객체1을 선언
    std::unique_ptr<studentPtr> up1; //unique_ptr: studentPtr을 가리키는 포인터 변수

    //delete없이 관리하는법
    //방법1. 클래스1Ptr형을 가리키는 unique_ptr 객체2를 선언하면서 원하는 값으로 초기화 (make_unique 사용)
    //std::unique_ptr<studentPtr> up2{ std::make_unique<studentPtr>(student{"name",1234567, 100}) };  //delete하지 않아도 메모리 누수 없음

    //방법2. make_unique라는 함수를 studentPtr로 만들어줌.
    auto up2{std::make_unique<studentPtr> (student{"name",1234567,100}) }; 
    
    //unique_ptr 객체1에 unique_ptr 객체2를 이동, unique_ptr 객체1이 가리키는 값을 출력
    up1 = std::move(up2); up1->print();

    //클래스1Ptr형을 가리키는 shared_ptr 객체1을 선언하면서, 원하는 값으로 초기화
    //shared_ptr 객체1에서 use_count 멤버함수 호출한 값을 출력
    auto shp1{std::make_shared<studentPtr>(student{"kim",2345678,90})};
    std::cout << shp1.use_count() << std::endl;
    
    //클래스1Ptr형을 가리키는 shared_ptr 객체2를 선언하면서 shared_ptr 객체1로 초기화
    //shared_ptr 객체2에서 use_count 멤버함수 호출한 값을 출력
    std::shared_ptr<studentPtr> shp2{shp1};
    std::cout << shp1.use_count() << " " << shp2.use_count() << std::endl;
   
    //클래스1Ptr형을 가리키는 weak_ptr 객체1을 선언하면서 shared_ptr 객체1로 초기화
    std::weak_ptr<studentPtr> wp1{ shp1 };
    std::cout << shp1.use_count() << " " << shp2.use_count() << std::endl;

    //shared_ptr 객체1에서 reset 멤버함수를 호출한 후
    shp1.reset(); //이제 shared ptr이 가리키던 메모리 가리키지 않고 null

    //shared_ptr 객체2에서 use_count 멤버함수 호출한 값을 출력
    std::cout << shp1.use_count() << " " << shp2.use_count() <<std::endl; //sh1은 0(메모리없음) sh2는 1나옴

    // weak_ptr 객체1에서 expired 멤버함수를 호출하여 expired가 아니면 (메모리가 있으면)
    if (!wp1.expired()) shp1 = wp1.lock(); //wp1이 expired가 아니라면(=메모리가 있다면) weak ptr을 shared ptr로
    std::cout << shp1.use_count() << " " << shp2.use_count() << std::endl;

    return 0;
}