  //Definition for singly-linked list.
  struct ListNode {
      int val;
      ListNode* next;
      ListNode() : val(0), next(nullptr) {}
      ListNode(int x) : val(x), next(nullptr) {}
      ListNode(int x, ListNode* next) : val(x), next(next) {}
  };

class Solution {
public:
    ListNode* reverse(ListNode* node)
    {
        ListNode* prev = nullptr;
        while(node)
        {
            ListNode* next_node = node->next;
            node->next = prev;
            prev = node;
            node = next_node;
        }
        return prev;
    }

    ListNode* get_kth_node(ListNode* node, int k)
    {
        k -= 1;
        while(node and k>0)
        {
            node=  node->next;
            k--;
        }
        return node;
    }
    ListNode* reverseKGroup(ListNode* head, int k) 
    {
        ListNode* prev= nullptr;
        ListNode* curr = head;

        while(curr)
        {
            ListNode* kth_node = get_kth_node(curr,k);

            if(!kth_node)
            {
                prev->next = curr;
                break;
            }

            ListNode* next_ahead = kth_node->next;
            kth_node->next = nullptr;

            if(head == curr)
            {
                head = reverse(curr);
            }
            else
            {
                prev->next = reverse(curr);
            }
            prev = curr;
            curr = next_ahead;
        }
        return head;
    }
};