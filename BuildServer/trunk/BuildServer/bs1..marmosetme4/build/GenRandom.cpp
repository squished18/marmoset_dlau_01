#include <iostream>
#include <stdlib.h>     // srand, rand
#include <time.h>       // time

int rand_int(int min_terms, int max_terms);
std::string random_string( size_t length );
void gen_message(Message* & to_init, int min_length, int max_length);
void print_node(Node* n);


int rand_int(int min_terms, int max_terms){
    return rand() % (max_terms - min_terms + 1) + min_terms;
}

std::string random_string( size_t length )
{
    auto randchar = []() -> char
    {
        const char charset[] =
        "0123456789"
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "abcdefghijklmnopqrstuvwxyz";
        const size_t max_index = (sizeof(charset) - 1);
        return charset[ rand() % max_index ];
    };
    std::string str(length,0);
    std::generate_n( str.begin(), length, randchar );
    return str;
}

void gen_message(Message* & to_init, int min_length, int max_length){
    int len = rand_int(min_length,max_length);
    for(int i = 0; i < len; i++){
        unsigned int id = i + 1;
        std::string frag = random_string(5);
        to_init -> insert(id,frag);
    }
}

void print_node(Node* n){
    std::cout<<"ID: "<<n -> identifier<<std::endl;
    std::cout<<"FRAG: "<<n -> fragment<<std::endl;
}
