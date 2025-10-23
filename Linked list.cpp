#include <iostream>
#include <list>
using namespace std;

class Node {

public:
  int data;
  Node *next;

  Node(int data) {
    this->data = data;
    this->next = NULL;
  }
};

void InsertAtHead(Node *&head, int d) {
  Node *temp = new Node(d);
  temp->next = head;
  head = temp;
}
void InsertAtTail(Node *&tail, int d) {

  Node *temp = new Node(d);
  tail->next = temp;
  tail = temp;
}
void InsertAtPosition(Node *&tail, Node *&head, int pos, int d) {
  if (pos == 0) {
    InsertAtHead(head, d);
    return;
  }
  Node *newnode = new Node(d);
  Node *temp = head;
  int cnt = 0; // current position
  while (cnt < pos - 1) {
    temp = temp->next;
    cnt++;
  }

  newnode->next = temp->next;
  temp->next = newnode;
}

void updatenode(Node *&head, int pos, int d) {
  Node *temp = head;
  int cnt = 0;
  while (cnt < pos) {
    temp = temp->next;
    cnt++;
  }
  temp->data = d;
}
void deletenode(Node *&head, int pos) {
  if (pos == 0)
    head = head->next;
  Node *temp = head;
  int cnt = 0;
  while (cnt < pos - 1) {
    temp = temp->next;
    cnt++;
  }
  temp->next = temp->next->next;
}

void delete_alternate(Node *&head) {
  Node *curr = head;
  Node *temp;

  while (curr != NULL && curr->next != NULL) {
    temp = curr->next;
    curr->next = temp->next;
    delete temp;
    curr = curr->next;
  } 
}

  void print(Node *&head) {
    Node *temp = head;
    while (temp != NULL) {
      cout << temp->data << " ";
      temp = temp->next;
    }
    cout << endl; // add this
  }
void removeDuplicates(Node*& head){
    Node* temp = head;
    while(temp != NULL && temp->next != NULL)
        if(temp->data == temp->next->data){
            Node* dup=temp-> next;
            temp->next = temp->next->next;
            delete dup;

        }
        else{
            temp=temp->next;
        }
}
void print_reverse(Node*& head){
    Node* temp = head;
    if(temp == NULL)
        return;
    print_reverse(temp->next);
    cout<<temp->data<<" ";
  
}

Node* reverse(Node*& head){
    Node* prev = NULL;
    Node* curr = head;
    Node* next = NULL;
    while(curr != NULL){
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    return prev;
    }

Node* reverse_part(Node*& head, int k){
    Node* prev = NULL;
    Node* curr = head;
    Node* next = NULL;  
    int cnt = 0;
    while(curr != NULL && cnt < k){
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
        cnt++;
    }
    if(curr != NULL){
        head->next = reverse_part(curr, k);
    }  
return prev;
}

int main() {

  Node *node1 = new Node(10);
  Node *head = node1;
  Node *tail = node1;
  InsertAtTail(tail, 20);
  InsertAtTail(tail, 20);
  InsertAtTail(tail, 30);
  InsertAtTail(tail, 40);
  InsertAtTail(tail, 40);
  InsertAtTail(tail, 40);
  InsertAtTail(tail, 50);
  InsertAtTail(tail, 50);
  print(head);
  Node* temp=reverse(head);
  print(temp);


  return 0;
}