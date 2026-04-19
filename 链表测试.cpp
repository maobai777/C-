#include<bits/stdc++.h>
using namespace std;

struct ListNode {
	int value;
	ListNode *next;
	ListNode(int x): value(x), next(nullptr) {}
};

int main()
{
	ListNode *head = new ListNode(1);
	head -> next = new ListNode(2);
	head -> next -> next = new ListNode(3);
	cout << head -> next ->next -> value << endl;
	return 0;
}
