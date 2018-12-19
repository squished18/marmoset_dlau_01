#define MARMOSET_TESTING

#include <iostream>
#include <math.h>
#include <cmath>
#include <algorithm>
#include <string>
#include <stdlib.h>     // srand, rand
#include <time.h>       // time
#include "MemCheck/inc/MemCheck.hpp"
#include "MemCheck/inc/MemCheck_HashTable.hpp"

#include "Message_public.h"
#include "Message.cpp"

#include "GenRandom.cpp"

void staticInstantiateMessage(int id, std::string frag, int numberOfPakets){
	//Statically instantiate a message
	Message static_message;
	static_message.insert(id, frag);
	for(int i=0; i<numberOfPakets; i++){
		static_message.insert(id+i, frag);
	}
}

int main(){
	const int TEST_RUNS = 10;
	const int MIN_TERM = 5;
	const int MAX_TERM = 10;
	srand (time(NULL));

	try{
		for(int i=0; i < TEST_RUNS; i++){
			int random_id = rand_int(MIN_TERM, MAX_TERM);
			int random_length  = rand_int(MIN_TERM, MAX_TERM);
			std::string random_frag = random_string(random_length);
			int numberOfPakets = rand_int(MIN_TERM, MAX_TERM);

			//Statically instantiate a message
			staticInstantiateMessage(random_id, random_frag, numberOfPakets);

			//Dynamically allocate a message
			Message * dynamic_message = new Message();
			for(int i=0; i<numberOfPakets; i++){
				dynamic_message -> insert(random_id+i, random_frag);
			}
			delete dynamic_message;

			//Check there is no segmentation fault

		}
		//Chech there is no memory leak
		if (MemCheck::check_memleak()) {
			//std::cout << "ERROR: Empty Message inserted and then deallocated, statically and dynamically. Memory leak detected. Check Message constructor and destructor." << std::endl;
			return 1;
		}
	}catch(...){
		return 2;
	}
	return 0;
}