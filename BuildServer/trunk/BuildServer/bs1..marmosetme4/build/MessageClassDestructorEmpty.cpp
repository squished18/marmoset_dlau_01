#define MARMOSET_TESTING

#include <iostream>
#include <math.h>
#include <stdlib.h>
#include <time.h>
#include <cmath>

#include "MemCheck/inc/MemCheck.hpp"
#include "MemCheck/inc/MemCheck_HashTable.hpp"

#include "Message_public.h"
#include "Message.cpp"

void staticInstantiateMessage(){
	Message static_message;
}

int main(){
	const int TEST_RUNS = 10;

	try{
		for(int i=0; i < TEST_RUNS; i++){

			//Message static_message;
			staticInstantiateMessage();

			Message * dynamic_message = new Message();
			delete dynamic_message;
			//static_message.~Message();

			//Check there is no segmentation fault

		}
		//Chech there is no memory leak
		if (MemCheck::check_memleak()) {
			//std::cout << "ERROR: Empty Message instantiated and deallocated, statically and dynamically. Memory leak detected. Check Message constructor and destructor." << std::endl;
			return 1;
		}
	}catch(...){
		return 2;
	}
	return 0;

}