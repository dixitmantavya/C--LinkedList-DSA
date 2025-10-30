#include <iostream>
#include <vector>
using namespace std;

class Node {
public:
    int data;    // stores value of node
    Node *next;  // pointer to next node

    // Constructor to initialize node with data
    Node(int data) {
        this->data = data;
        this->next = NULL;
    }
};

// Insert new node at the beginning
void InsertAtHead(Node *&head, int d) {
    Node *temp = new Node(d); // create new node
    temp->next = head;        // new node points to current head
    head = temp;              // update head to new node
}

// Insert new node at the end
void InsertAtTail(Node *&tail, int d) {
    Node *temp = new Node(d); // create new node
    tail->next = temp;        // old tail points to new node
    tail = temp;              // update tail
}

// Insert node at specific position (0-based index)
void InsertAtPosition(Node *&tail, Node *&head, int pos, int d) {
    if (pos == 0) {           // insert at head
        InsertAtHead(head, d);
        return;
    }

    Node *newnode = new Node(d);
    Node *temp = head;
    int cnt = 0;

    // move to node before desired position
    while (cnt < pos - 1 && temp->next != NULL) {
        temp = temp->next;
        cnt++;
    }

    // insert node
    newnode->next = temp->next;
    temp->next = newnode;
}

// Delete node at a given position (memory-safe)
void deletenode(Node *&head, int pos) {
    if (head == NULL) return; // empty list

    // Delete head node
    if (pos == 0) {
        Node *temp = head;
        head = head->next;
        delete temp;
        return;
    }

    Node *temp = head;
    int cnt = 0;

    // move to node before target
    while (cnt < pos - 1 && temp->next != NULL) {
        temp = temp->next;
        cnt++;
    }

    if (temp->next == NULL) return; // invalid pos

    Node *nodeToDelete = temp->next;
    temp->next = nodeToDelete->next;
    delete nodeToDelete;
}

// Delete every alternate node
void delete_alternate(Node *&head) {
    Node *curr = head;
    Node *temp;

    while (curr != NULL && curr->next != NULL) {
        temp = curr->next;        // node to delete
        curr->next = temp->next;  // skip node
        delete temp;
        curr = curr->next;        // move to next valid node
    }
}

// Print linked list
void print(Node *&head) {
    Node *temp = head;
    while (temp != NULL) {
        cout << temp->data << " ";
        temp = temp->next;
    }
    cout << endl;
}

// Remove consecutive duplicate nodes
void removeDuplicates(Node *&head) {
    Node *temp = head;
    while (temp != NULL && temp->next != NULL) {
        if (temp->data == temp->next->data) {
            Node *dup = temp->next;
            temp->next = temp->next->next;
            delete dup;
        } else {
            temp = temp->next;
        }
    }
}

// Print linked list in reverse using recursion
void print_reverse(Node *&head) {
    if (head == NULL)
        return;
    print_reverse(head->next);
    cout << head->data << " ";
}

// Reverse entire linked list
Node *reverse(Node *&head) {
    Node *prev = NULL;
    Node *curr = head;
    Node *next = NULL;

    while (curr != NULL) {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    return prev;
}

// Reverse linked list in parts of size k
Node *reverse_part(Node *&head, int k) {
    Node *prev = NULL;
    Node *curr = head;
    Node *next = NULL;
    int cnt = 0;

    while (curr != NULL && cnt < k) {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
        cnt++;
    }

    if (curr != NULL) {
        head->next = reverse_part(curr, k); // recursive call
    }

    return prev;
}

// Compare two linked lists for equality
bool checkEqual(Node *&head1, Node *&head2) {
    Node *temp1 = head1;
    Node *temp2 = head2;

    while (temp1 != NULL && temp2 != NULL) {
        if (temp1->data != temp2->data)
            return false;
        temp1 = temp1->next;
        temp2 = temp2->next;
    }

    return (temp1 == NULL && temp2 == NULL); // true if both ended
}

// Return length of linked list
int getLength(Node *head) {
    Node *temp = head;
    int length = 0;
    while (temp != NULL) {
        length++;
        temp = temp->next;
    }
    return length;
}

// Move head pointer forward by k nodes
Node *moveHeadByk(Node *head, int k) {
    Node *temp = head;
    while (k-- && temp != NULL) {
        temp = temp->next;
    }
    return temp;
}

// Find intersection point of two linked lists
Node *getIntersection(Node *head1, Node *head2) {
    int l1 = getLength(head1);
    int l2 = getLength(head2);

    Node *temp1 = head1;
    Node *temp2 = head2;

    // Align the heads if lengths differ
    if (l1 > l2) {
        temp1 = moveHeadByk(head1, l1 - l2);
    } else {
        temp2 = moveHeadByk(head2, l2 - l1);
    }

    // Move both pointers until intersection or end
    while (temp1 != NULL && temp2 != NULL) {
        if (temp1 == temp2)
            return temp1;
        temp1 = temp1->next;
        temp2 = temp2->next;
    }

    return NULL; // no intersection
}

// Remove kth node from end (by reversing list)
Node* RemoveKthnodefromend(Node* &head, int k) {
    if (head == NULL)
        return NULL;
    head = reverse(head);
    deletenode(head, k - 1); 
    head = reverse(head);

    return head;
}

// Remove kth node from end (efficient two-pointer method)
Node* RemoveKthnodefromend_alternate(Node* &head, int k) {
    Node* temp1 = head;
    Node* temp2 = head;
    int count = k;

    // Move temp2 k nodes ahead
    while(count != 0){
        temp2 = temp2->next;
        count--;
    }

    // If we need to remove head
    if(temp2 == NULL){
        Node* temp = head;
        head = head->next;
        delete temp;
        return head;
    }
    
    // Move both pointers until temp2 reaches end
    while(temp2->next != NULL){
        temp1 = temp1->next;
        temp2 = temp2->next;
    }

    // Remove kth node from end
    Node* temp = temp1->next;
    temp1->next = temp1->next->next;
    delete temp;

    return head;
}
Node* mergedLinkedList(Node* &head1,Node* &head2){
    Node* dummy=new Node(-1);
    Node* temp1=head1;
    Node* temp2=head2;
    Node* temp3=dummy;

    while(temp1!=NULL && temp2!=NULL){
        if(temp1->data<temp2->data){
            temp3->next=temp1;
            temp1=temp1->next;
        }
        else{
            temp3->next=temp2;
            temp2=temp2->next;
        }
        temp3 = temp3->next;
    }
    if(temp1!=NULL){
        temp3->next=temp1;
    }
    else{
        temp3->next=temp2;
    }   
     // The merged list starts after dummy node
    Node* mergedHead = dummy->next;
    delete dummy; // Free the dummy node memory
    return mergedHead;
}
Node* mergeKLinkedList(vector<Node*> &l ){

    while(l.size()>1){
        Node* merge=mergedLinkedList(l[0],l[1]);
        l.push_back(merge);
        l.erase(l.begin());
        l.erase(l.begin());
    }
    return l[0];
}
int middle(Node* head){
    Node* temp1=head;
    Node* temp2=head;
    int c;
    while(temp2!=NULL && temp2->next!=NULL){
        temp1=temp1->next;
        temp2=temp2->next->next;

    }
    c=temp1->data;
    return c;
}
bool cycle(Node* head){

    Node* temp1=head;
    Node* temp2=head;
    while(temp2!=NULL && temp2->next!=NULL){
        temp1=temp1->next;
        temp2=temp2->next->next;
        if(temp1==temp2){
            return true;
        }
        
    }
    return false;
}

Node* removeCycle(Node* head) {
    Node* temp1 = head;
    Node* temp2 = head;

    // Detect cycle safely
    while (temp2 != NULL && temp2->next != NULL) {
        temp1 = temp1->next;
        temp2 = temp2->next->next;
        if (temp1 == temp2)
            break;
    }

    // No cycle found
    if (temp2 == NULL || temp2->next == NULL)
        return head;

    // Move one pointer to head
    temp2 = head;

    // Find the start of the loop
    while (temp1 != temp2) {
        temp1 = temp1->next;
        temp2 = temp2->next;
    }

    // Find last node in the cycle
    while (temp1->next != temp2) {
        temp1 = temp1->next;
    }

    // Break the cycle
    temp1->next = NULL;

    return head;
}

bool checkPalindrome(Node* head) {
    if (head == NULL || head->next == NULL)
        return true;

    Node* slow = head;
    Node* fast = head;

    // Step 1: Find middle
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
    }

    // Step 2: Reverse second half
    Node* secondHalf = reverse(slow);
    Node* firstHalf = head;

    // Step 3: Compare both halves
    Node* temp2 = secondHalf;
    bool palindrome = true;
    while (temp2 != NULL) {
        if (firstHalf->data != temp2->data) {
            palindrome = false;
            break;
        }
        firstHalf = firstHalf->next;
        temp2 = temp2->next;
    }

    // Optional Step 4: Restore list
    reverse(secondHalf);

    return palindrome;
}


int main() {
    Node *node1 = new Node(1);
    Node *head1 = node1;
    Node *tail = node1;

    // Creating first list
    InsertAtTail(tail, 3);
    InsertAtTail(tail, 5);
    InsertAtTail(tail, 7);
    InsertAtTail(tail, 9);
    print(head1);

    Node *node2 = new Node(2);
    Node *head2 = node2;
    Node *tail2 = node2;

    // Creating second list
    InsertAtTail(tail2, 4);
    InsertAtTail(tail2, 7);
    InsertAtTail(tail2, 8);
    InsertAtTail(tail2, 10);
    print(head2);

    Node *node3 = new Node(2);
    Node *head3 = node3;
    Node *tail3 = node3;

    // Creating second list
    InsertAtTail(tail3, 4);
    InsertAtTail(tail3, 7);
    InsertAtTail(tail3, 8);
    InsertAtTail(tail3, 10);
    print(head3);

    vector<Node*> l;
    l.push_back(head1);
    l.push_back(head2);
    l.push_back(head3);

    cout<<middle(node1)<<endl;


    return 0;
}
