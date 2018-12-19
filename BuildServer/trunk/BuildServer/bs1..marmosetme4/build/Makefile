ARFLAGS  = rcs
CXXFLAGS = -O2 -std=c++11 -Iinc

all: clean permissions MemCheck/libMemCheck.a MemCheck/obj Message Message_Canonical NodeConstructor NodeGetFragment NodeGetNext  MessageClassConstructor MessageClassDestructorEmpty MessageClassInsertAtHead MessageClassListOrdered MessageClassDestructorSingle MessageClassDestructorMultiple

clean:
	rm -rf *.o Message Message_Canonical NodeConstructor NodeGetFragment MessageClassConstructor MessageClassDestructorEmpty MessageClassInsertAtHead MessageClassListOrdered MessageClassDestructorSingle MessageClassDestructorMultiple

permissions:
	chmod +x $(wildcard *.py)

# main static lib
MemCheck/libMemCheck.a: MemCheck/obj/MemCheck.o MemCheck/obj/MemCheck_HashTable.o
	$(AR) $(ARFLAGS) $@ $^

MemCheck/obj/%.o: MemCheck/src/%.cpp MemCheck/inc/* | MemCheck/obj
	$(CXX) $(CXXFLAGS) -c -o $@ $<

MemCheck/obj:
	mkdir -p $@

Message: Message.cpp
	g++ -std=c++11 Message.cpp -o Message
	chmod +x Message

Message_Canonical: Message_Canonical.cpp
	g++ -std=c++11 Message_Canonical.cpp -o Message_Canonical
	chmod +x Message_Canonical

NodeConstructor:
	g++ -std=c++11 NodeConstructor.cpp -o NodeConstructor
	chmod +x NodeConstructor
	
NodeGetFragment:
	g++ -std=c++11 NodeGetFragment.cpp -o NodeGetFragment
	chmod +x NodeGetFragment

NodeGetNext:
	g++ -std=c++11 NodeGetNext.cpp -o NodeGetNext
	chmod +x NodeGetNext

MessageClassConstructor:
	g++ -std=c++11 MessageClassConstructor.cpp -o MessageClassConstructor
	chmod +x MessageClassConstructor

MessageClassDestructorEmpty: 
	g++ -std=c++11 MessageClassDestructorEmpty.cpp -o MessageClassDestructorEmpty -L MemCheck/ -lMemCheck
	chmod +x MessageClassDestructorEmpty
	
MessageClassDestructorSingle: 
	g++ -std=c++11 MessageClassDestructorSingle.cpp -o MessageClassDestructorSingle -L MemCheck/ -lMemCheck
	chmod +x MessageClassDestructorSingle
	
MessageClassDestructorMultiple: 
	g++ -std=c++11 MessageClassDestructorMultiple.cpp -o MessageClassDestructorMultiple -L MemCheck/ -lMemCheck
	chmod +x MessageClassDestructorMultiple

MessageClassInsertAtHead:
	g++ -std=c++11 MessageClassInsertAtHead.cpp -o MessageClassInsertAtHead
	chmod +x MessageClassInsertAtHead

MessageClassListOrdered:
	g++ -std=c++11 MessageClassListOrdered.cpp -o MessageClassListOrdered
	chmod +x MessageClassListOrdered
