#define MARMOSET_TESTING
#include <algorithm> 
#include <iostream>
#include <stdlib.h>     // srand, rand
#include <time.h>       // time
#include <cmath>        // pow
#include "Message_public.h"
#include "Message.cpp"

#include "GenRandom.cpp"


int main(){
    const int MIN_TERMS = 0;
    const int MAX_TERMS = 16;
    const int TEST_RUNS = 10;
    const int STRING_LENGTH = 5;
    bool tests_passed = true;
    int return_code = 0;
    srand (time(NULL));
    try{
        for (int run = 0; tests_passed && run < TEST_RUNS; run++) {
            //randomly generate id and frag
            unsigned int id = rand_int(MIN_TERMS,MAX_TERMS);
            std::string frag = random_string(STRING_LENGTH);
            //use student constructor
            Node* student_node = new Node(id,frag);
            //generate next node
            id = rand_int(MIN_TERMS,MAX_TERMS);
            frag = random_string(STRING_LENGTH);
            Node* next_node = new Node(id,frag);
            //set next node to p_next
            student_node -> p_next = next_node;

            //check if  
            if(student_node -> get_next() != next_node)
                return_code = 1;
            std::cout<<"TEST #"<<run<<std::endl;
            print_node(student_node);
            std::cout<<"NEXT"<<run<<std::endl;
            print_node(next_node);
            std::cout<<std::endl;

            delete student_node;
            delete next_node;
            if (return_code != 0) break;
        }
    } catch(...){
        return 3;
    }
    return return_code;
}