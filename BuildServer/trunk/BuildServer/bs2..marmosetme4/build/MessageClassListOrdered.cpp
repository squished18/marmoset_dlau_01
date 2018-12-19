#define MARMOSET_TESTING
#include <algorithm> 
#include <iostream>
#include <stdlib.h>     // srand, rand
#include <time.h>       // time
#include <cmath>        // pow
// #include "MemCheck/inc/MemCheck.hpp"
// #include "MemCheck/inc/MemCheck_HashTable.hpp"
#include "Message_public.h"
#include "Message.cpp"
#include "GenRandom.cpp"

bool is_order(const Message* m){
    std::cout<<"STUDENT ID:";
    int id = 0;
    Node * current = m->head;
    while(current != nullptr){
        std::cout<< current -> identifier <<' ';
        if(current -> identifier < id)return false;
        id = current -> identifier;
        current = current -> get_next();
    }
    return true;
}
int main(){
    const int MIN_TERMS = 1;
    const int MAX_TERMS = 16;
    const int TEST_RUNS = 10;
    const int STRING_LENGTH = 5;
    bool tests_passed = true;
    int return_code = 0;
    srand (time(NULL));
    try{
        for (int run = 0; tests_passed && run < TEST_RUNS; run++) {
            //use student constructor
            Message* student_message = new Message();
            gen_message(student_message,MIN_TERMS,MAX_TERMS);

            std::cout<<"TEST #"<<run<<std::endl;
            std::cout<<"STUDENT MESSAGE: ";
            student_message -> print_message();


            //check if  
            if(!is_order(student_message))
                return_code = 1;
            std::cout<<std::endl;
            delete student_message;
            if (return_code != 0) break;
            std::cout<<"PASSED"<<std::endl;
            std::cout<<std::endl;
        }
    } catch(...){
        return 3;
    }
    return return_code;
}