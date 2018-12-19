#define MARMOSET_TESTING

#include <iostream>
#include "Message_public.h"
#include "Message.cpp"

int main(){
	const int TEST_RUNS = 10;

	try {
		for(int i=0; i < TEST_RUNS; i++){
			Message * message = new Message();
			//Check the head pointer is nullptr
			if(message -> head != nullptr){
				//std::cout << "ERROR: Message::Message does not initialize the head pointer to nullptr."
				return 1;
			}
			delete message;
		}
    }
    catch(...) {
		return 2;
	}
	return 0;
}
