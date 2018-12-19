#include <iostream>
#include <cstdlib>
#include <string>
#include "Message.h"

Message::Message() {
    head = nullptr;
}

Message::~Message() {
    Node *node = head;
    while (node != nullptr) {
        Node *tmp = node;
        node = node->p_next;
        delete tmp;
    }
    head = nullptr;
}

void Message::insert( unsigned int id, std::string fragment) {
    if (head == nullptr) {
        if (id != 0)
            head = new Node(0, "");
        else 
            head = new Node(id, fragment);
    }

    Node *node = head;
    static int largest_id = 0;

    while (node->p_next != nullptr) {
        if (node->identifier >= id) {
            node->fragment = fragment;
            return;
        }
        node = node->p_next;
    }
    for (int i = largest_id; i < id; i ++) {
        if (i == id - 1)
            node->p_next = new Node(i + 1, fragment);
        else 
            node->p_next = new Node(i + 1, "");
        node = node->p_next;
    }

    if (id > largest_id)
        largest_id = id;
}

void Message::print_message() {
    Node *node = head;
    std::string concat_message = "";
    while (node != nullptr) {
        if (node->get_fragment() == "EOT") {
            std::cout << concat_message << std::endl;
            return;
        }
        else if (node->get_fragment() == "") {
            concat_message += "... ";
        } else {
            concat_message += (node->get_fragment() + " ");
        }
        node = node->p_next;
    }

    concat_message += "???";
    std::cout << concat_message << std::endl;
}
Node *Node::get_next() {
    return p_next;
}

std::string Node::get_fragment() {
    return fragment;
}

Node::Node( unsigned int id, std::string frag ) {
    identifier = id;
    fragment = frag;
}

int main() {
    Message message;
    std::string id;
    std::string fragment;
    for(;;) {
        std::cin >> id;
        if (id == "-1") {
            message.print_message();
        } else if (id == "-2") {
            return 0;
        } else {
            std::cin >> fragment;
            message.insert(stof(id), fragment);
        }
    }
    return 0;
}