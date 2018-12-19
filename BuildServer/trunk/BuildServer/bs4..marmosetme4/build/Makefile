all: clean permissions TestDriver.class

clean:
	rm -f *.class

permissions:
	chmod +x *.py

TestDriver.class: TestDriver.java Question_2.class
	javac TestDriver.java

Question_2.class: Question_2.java
	javac Question_2.java


