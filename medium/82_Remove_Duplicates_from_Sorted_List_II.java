// never solving a problem in java again, how is it this hard to get 0ms?
// 0ms

/**
 * Definition for singly-linked list.
 * public class ListNode {
 *     int val;
 *     ListNode next;
 *     ListNode() {}
 *     ListNode(int val) { this.val = val; }
 *     ListNode(int val, ListNode next) { this.val = val; this.next = next; }
 * }
 */
class Solution {
    public ListNode deleteDuplicates(ListNode head) {
        if(head == null) return head;
        ListNode startNode = new ListNode(head.val - 1, head);
        ListNode prevNode = startNode, currNode = head;

        while(currNode != null && currNode.next != null) {
            if(currNode.next.val == currNode.val) {
                while(currNode.next != null && currNode.next.val == currNode.val) currNode = currNode.next;
                prevNode.next = currNode.next;
            } else {
                prevNode = currNode;
            }
            currNode = currNode.next;
        }

        return startNode.next;
    }
}