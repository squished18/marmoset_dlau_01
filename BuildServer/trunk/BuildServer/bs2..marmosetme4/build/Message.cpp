#include <iostream>
#include <fstream>
#include "Message.h"

#ifndef MARMOSET_TESTING
int main(int argc, char * argv[]);
void read_input(std::istream & in, int & code, std::string & fragment);
void test_dealloc();
#endif

#ifndef MARMOSET_TESTING
int main(int argc, char * argv[])
{
    // test_dealloc();

    Message msg_1;
    std::ifstream fin;
    int input_code{0};
    std::string input_frag;

    if (argc > 1)
    {
        std::string input_filename{argv[1]};
        fin.open(input_filename);
    }

    do {
        if (argc > 1)
            read_input(fin, input_code, input_frag);
        else
            read_input(std::cin, input_code, input_frag);

        if (input_code == -1)
        {
            msg_1.print_message();
        }
        else if (input_code >= 0)
        {
            msg_1.insert(input_code, input_frag);
        }
    } while (input_code != -2);

    return 0;
}

void read_input(std::istream & in, int & code, std::string & fragment)
{
    in >> code;

    if (code >= 0)
        in >> fragment;
}

void test_dealloc()
{
    Message test_msg;

    test_msg.insert(10, "EOT");
    test_msg.insert(4, "e");
    test_msg.insert(2, "c");
    test_msg.print_message();
}

#endif

Node::Node (unsigned int id, std::string frag)
{
    identifier=id;
    fragment=frag;
    p_next=nullptr;
}

Node * Node::get_next()
{
    return p_next;
}

std::string Node::get_fragment()
{
    return fragment;
}

Message::Message()
{
    head=nullptr;
}

Message::~Message()
{
    Node * traverse{head};
    Node * traverse_next{nullptr};

    if (head != nullptr)
    {
        while (traverse->p_next != nullptr)
        {
            traverse_next = traverse->p_next;
            delete traverse;
            traverse = traverse_next;
        }
        delete traverse;
    }
}

void Message::insert(unsigned int id, std::string fragment)
{
    Node * new_Node{new Node(id, fragment)};

    if (head == nullptr)
    {
        head = new_Node;
    }
    else
    {
        Node * traverse = head;
        while (traverse->p_next != nullptr &&
               traverse->p_next->identifier < new_Node->identifier)
        {
            traverse = traverse->p_next;
        }

        if (traverse->identifier > new_Node->identifier)
        {
            new_Node->p_next = head;
            head = new_Node;
        }
        else
        {
            new_Node->p_next = traverse->p_next;
            traverse->p_next = new_Node;
        }
    }
}

void Message::print_message()
{
    Node * traverse {head};
    bool first_packet {true};
    bool encountered_EOT {false};
    int current_id{0};

    if (head == nullptr)
        std::cout << "???";
    else
    {
        while (traverse != nullptr && !encountered_EOT)
        {
            while (traverse->identifier > current_id)
            {
                if (first_packet)
                    first_packet = false;
                else
                    std::cout << " ";

                std::cout << "...";
                current_id++;
            }

            if (first_packet)
                first_packet = false;
            else
                std::cout << " ";

            if (traverse->fragment == "EOT")
                encountered_EOT = true;
            else
                std::cout << traverse->fragment;

            current_id++;
            traverse = traverse->p_next;
        }
        if (!encountered_EOT)
        {
            std::cout << " ???";
        }
    }


    std::cout << std::endl;
}
