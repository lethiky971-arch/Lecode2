/* 两个链表相加
*  创建一个列表
*  指向两个列表的首地址
*		判断是否nullptr，否则将当前的值存储下来
*			用 || 判断是否继续
*		用/10表示进位，%10表示留下来的数
*		将%10的数存储到当前值，/10暂记
*		判断进位是否大于0
*  创建函数打印链表
*/

#include <iostream>

struct ListNode
{
	int val;
	ListNode* next;
	ListNode() : val(0), next(nullptr) {}
	ListNode(int x) : val(x), next(nullptr) {}
	ListNode(int x, ListNode* next) : val(x), next(next) {}
};

class Solution
{
public:
	ListNode* addTwoNumbers(ListNode* l1, ListNode* l2)
	{
		ListNode* dummy = new ListNode(0);
		// 使用虚拟指针可以避免对头节点的特殊处理
		ListNode* current = dummy;
		int carry = 0;

		while (l1 || l2)
		{
			int x = (l1 != nullptr) ? l1->val : 0;
			int y = (l2 != nullptr) ? l2->val : 0;
			int total = x + y + carry;

			carry = total / 10;
			current->next = new ListNode(total % 10);
			current = current->next;

			if (l1) l1 = l1->next;
			if (l2) l2 = l2->next;
		}

		if (carry > 0)
		{
			current->next = new ListNode(carry);
		}

		return dummy->next;
		// 返回的是头节点
	}
};

void printList(ListNode* current)
{
	while (current)
	{
		std::cout << current->val;
		if (current->next) std::cout << " -> ";
		current = current->next;
	}
	std::cout << std::endl;
}

int main()
{
	ListNode* l1 = new ListNode(3);
	l1->next = new ListNode(4);
	l1->next->next = new ListNode(9);

	// 创建链表 l2: 4 -> 6 -> 5 (代表数字 564)
	ListNode* l2 = new ListNode(4);
	l2->next = new ListNode(6);
	l2->next->next = new ListNode(5);

	std::cout << "l1 (249): ";
	printList(l1);

	std::cout << "l2 (564): ";
	printList(l2);

	Solution sol;
	ListNode* result = sol.addTwoNumbers(l1, l2);

	std::cout << "Result: ";
	printList(result);
}