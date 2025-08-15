#include"Lazy_ptr.h"
#include"Student.h"
int main(){
  Lazy_ptr<int>jus(10);
  std::cout<<*jus<<std::endl;
  Lazy_ptr<Student>stud("Jack",20,10.5);
  stud->show();
  stud.reset("Nick",25,10.2);
  stud->show();
  (*stud).show();
  std::cout<<stud.is_construct();
 
}
