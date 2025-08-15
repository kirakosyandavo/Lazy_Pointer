#include <iostream>
#include<string>
class Student{
  public:  
    Student(const std::string& names,int ages,double grades):name{names},age{ages},grade{grades}{}
    void show(){
        std::cout<<"name is :"<<name<<std::endl;
        std::cout<<"age is :"<<age<<std::endl;
        std::cout<<"grade is :"<<grade<<std::endl;
    }
    private:
    std::string name;
    int age;
    double grade;
 };