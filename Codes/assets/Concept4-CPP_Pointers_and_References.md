# C++ Pointers and References

A quick reference for linked-list problems, especially LC 19 (Remove Nth Node From End of List) and LC 143 (Reorder List).

## 1. Objects, pointers and memory addresses

```cpp
struct ListNode {
    int val;
    ListNode* next;

    ListNode(int x, ListNode* next = nullptr)
        : val(x), next(next) {}
};
```

A **pointer** is a variable that stores a memory address.

```cpp
ListNode node(10);
ListNode* head = &node;
```

Assume the following illustrative memory addresses:

```text
                  head                            node
          Address: 2000                    Address: 1000
         +---------------+                 +---------------+
         |     1000      |  ------------>  | val = 10      |
         +---------------+                 | next = null   |
                                           +---------------+
```

| Expression | Type | Meaning |
|---|---|---|
| `node` | `ListNode` | The actual object |
| `&node` | `ListNode*` | Address of the object (1000) |
| `head` | `ListNode*` | Address stored in the pointer (1000) |
| `&head` | `ListNode**` | Address of the pointer itself (2000) |
| `*head` | `ListNode` (lvalue) | The object at the stored address |
| `head->val` | `int` (lvalue) | Access the object's value (10) |

**Pointers store addresses, not entire objects.**

## 2. Why do I sometimes pass `&head` and sometimes just `head`?

The argument must match the type expected by the function.

```cpp
void printNode(ListNode* p) {
    if (p) std::cout << p->val;
}

ListNode node(10);
ListNode* head = &node;

printNode(&node); // Correct: node is an object, so get its address
printNode(head);  // Correct: head already stores the object's address

// printNode(node);  // Error: ListNode is not ListNode*
// printNode(&head); // Error: ListNode** is not ListNode*
```

A pointer does not require an ampersand in every argument. It requires a pointer value, which can come from an address-of expression, another pointer, or a function returning a pointer.

```cpp
ListNode* p1 = &node;
ListNode* p2 = p1;
ListNode* p3 = nullptr;
```

## 3. What does "copy of the original pointer" mean?

```cpp
ListNode node(10);
ListNode* head = &node;
ListNode* temp = head;
```

```text
   head = 1000  ---------+
                         |
                         v
                   +-----------+
                   | val = 10  |  Address: 1000
                   +-----------+
                         ^
                         |
   temp = 1000  ---------+
```

`head` and `temp` are two different variables containing the same address. No new node was created.

### Changing the object through a pointer

```cpp
temp->val = 20;

std::cout << head->val; // 20
std::cout << temp->val; // 20
```

Both pointers lead to the same node.

### Changing the pointer itself

```cpp
temp = nullptr;

std::cout << head->val; // 20, still valid
// temp->val would be invalid because temp is null
```

Only `temp` changes. The original pointer `head` still points to the node.

## 4. Passing a pointer by value: `ListNode* head`

```cpp
void movePointer(ListNode* p) {
    p = p->next;
}

ListNode second(20);
ListNode first(10, &second);
ListNode* head = &first;

movePointer(head);
std::cout << head->val; // 10
```

Before the call, `head` points to the first node. Inside the function, `p` receives a copy of that address, then moves to the second node.

```text
Before: head -----> [10] -----> [20] -----> null
                     ^
                     p

Inside: head -----> [10] -----> [20] -----> null
                                 ^
                                 p
```

The caller's pointer does not move. However, the function can still modify the actual nodes:

```cpp
void changeValue(ListNode* p) {
    p->val = 99;
}

changeValue(head);
std::cout << head->val; // 99
```

## 5. Passing a pointer by reference: `ListNode*& head`

```cpp
void movePointer(ListNode*& p) {
    p = p->next;
}

ListNode second(20);
ListNode first(10, &second);
ListNode* head = &first;

movePointer(head);
std::cout << head->val; // 20
```

Here, `p` is an alias for the caller's pointer. It is not a separate pointer variable.

```text
Before: head / p ---> [10] ---> [20] ---> null

After:                [10] ---> [20] ---> null
                                  ^
                                  |
                              head / p
```

Reassigning `p` changes the original `head`.

**Important:** Pass `head` directly at the call site. In the parameter declaration, `&` means reference. It is not asking you to use the address-of operator in the call.

### Both approaches compared

| Operation inside function | `ListNode* p` | `ListNode*& p` |
|---|---|---|
| `p->val = 99` | Changes node | Changes node |
| `p->next = nullptr` | Changes node's link | Changes node's link |
| `p = p->next` | Changes local pointer | Changes caller's pointer |
| `p = nullptr` | Changes local pointer | Changes caller's pointer |
| Call syntax | `fun(head)` | `fun(head)` |

## 6. Pointer to pointer: `ListNode**`

A pointer to a pointer stores the address of another pointer variable. It is another way to modify the caller's pointer.

```cpp
void movePointer(ListNode** p) {
    *p = (*p)->next;
}

ListNode second(20);
ListNode first(10, &second);
ListNode* head = &first;

movePointer(&head); // Pass the address of the pointer
std::cout << head->val; // 20
```

| Parameter declaration | Call | Meaning |
|---|---|---|
| `ListNode* p` | `fun(head)` | Copy the address of the node |
| `ListNode*& p` | `fun(head)` | Refer to the original pointer |
| `ListNode** p` | `fun(&head)` | Pass the address of the pointer |

In C++, a reference to a pointer is often cleaner when the goal is simply to update the caller's pointer.

## 7. Understanding the symbols

| Syntax | Meaning |
|---|---|
| `ListNode* p;` | Declare a pointer to a ListNode |
| `ListNode& r = node;` | Declare a reference to a ListNode object |
| `ListNode*& r = head;` | Declare a reference to a ListNode pointer |
| `&node` | Address-of operator |
| `*p` | Dereference the pointer to access the object |
| `p->val` | Equivalent to `(*p).val` |

The meaning of `*` and `&` depends on whether they appear in a declaration or an expression.

## Pointer Parameters: Pass by Value vs. Pass by Reference

### 1. Pass by Value (`ListNode*`)

```cpp
void fun(ListNode* head) {
    head = nullptr;
}

ListNode* head = new ListNode(10);
fun(head);

cout << head->val; // 10
```

- A copy of the original pointer is passed.
- Reassigning `head` changes only the local pointer.
- The caller's pointer remains unchanged.

### 2. Pass by Reference (`ListNode*&`)

```cpp
void fun(ListNode*& head) {
    head = nullptr;
}

ListNode* head = new ListNode(10);
fun(head);

cout << (head == nullptr); // 1 (true)
```

- The parameter is an alias for the original pointer.
- Reassigning `head` changes the caller's pointer.

### 3. Modifying the Node Itself

```cpp
void fun(ListNode* head) {
    head->val = 20;
}

ListNode* head = new ListNode(10);
fun(head);

cout << head->val; // 20
```

- Works with both pass modes.
- Both pointers point to the same object in memory.

### Summary

| Operation | `ListNode* head` | `ListNode*& head` |
|---|---|---|
| `head = nullptr` | Local change | Original changes |
| `head = head->next` | Local change | Original changes |
| `head->val = 20` | Node changes | Node changes |
| `head->next = nullptr` | List changes | List changes |

**Key Takeaway:** Reassigning a pointer and modifying the object
it points to are two different operations.


## 8. Stack allocation vs. heap allocation (LC 19 dummy node)

### Automatic (commonly stack) allocation

```cpp
ListNode dummy(-1, head);
ListNode* slow = &dummy;
ListNode* fast = &dummy;

return dummy.next;
```

- `dummy` is an object, so use `&dummy` to initialize a pointer.
- The dummy object's lifetime ends automatically when the function returns.
- Do not call `delete &dummy`.
- Returning `dummy.next` is safe here because it points to a separate list node, not to the local dummy itself.

### Dynamic (heap) allocation

```cpp
ListNode* dummy = new ListNode(-1, head);
ListNode* slow = dummy;
ListNode* fast = dummy;

// After completing the list operations:
ListNode* newHead = dummy->next;
delete dummy;
return newHead;
```

- `new` creates an object dynamically and returns its address.
- `dummy` already has type `ListNode*`, so no `&` is needed.
- If you simply return `dummy->next` without deleting the dummy, you leak that allocation.

| | Automatic allocation | Dynamic allocation |
|---|---|---|
| Declaration | `ListNode dummy(-1, head);` | `ListNode* dummy = new ListNode(-1, head);` |
| Initialize pointer | `slow = &dummy;` | `slow = dummy;` |
| Member access | `dummy.next` | `dummy->next` |
| Cleanup | Automatic | Explicit `delete` (or an owning smart pointer) |

Prefer the local dummy object for LC 19.

## 9. Applying this to recursive reversal (LC 206 / LC 143)

### Recommended: pass pointer by value and return the new head

```cpp
ListNode* reverseList(ListNode* head) {
    if (!head || !head->next) return head;

    ListNode* newHead = reverseList(head->next);
    head->next->next = head;
    head->next = nullptr;

    return newHead;
}
```

Caller:

```cpp
head = reverseList(head);
```

Example:

```text
Before: head ---> [1] ---> [2] ---> [3] ---> null

After reversing the nodes, before assigning the returned pointer:
newHead --------> [3] ---> [2] ---> [1] ---> null
                                    ^
                                    |
                                   head

After head = reverseList(head), head points to node 3.
```

If you call only `reverseList(head);` and ignore its return value, the nodes are reversed, but the caller's pointer still points to node 1, which is now the tail.

### Alternative: explicitly update the caller's pointer by reference

```cpp
void reverseInPlace(ListNode*& head) {
    ListNode* prev = nullptr;
    ListNode* curr = head;

    while (curr) {
        ListNode* next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }

    head = prev; // Explicitly updates the caller's pointer
}
```

Caller:

```cpp
reverseInPlace(head);
```

Simply changing a parameter from `ListNode* head` to `ListNode*& head` does **not** automatically assign the returned pointer to the caller. You must explicitly modify the reference, as in `head = prev` above.

Be careful when using reference parameters recursively: passing `head->next` by reference aliases the actual link in the node, so reassigning that parameter can change the list structure.

## 10. Applying this to LC 19: Remove Nth Node From End

```cpp
class Solution {
public:
    // Time: O(N) | Auxiliary space: O(1)
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        ListNode dummy(-1, head);
        ListNode *slow = &dummy, *fast = &dummy;

        while (n--) fast = fast->next;

        while (fast->next) {
            slow = slow->next;
            fast = fast->next;
        }

        ListNode* toDel = slow->next;
        slow->next = toDel->next;
        delete toDel;

        return dummy.next;
    }
};
```

Why can we modify the original list although `head` is passed by value?

- Copying the pointer does not copy the nodes.
- `slow->next = toDel->next` modifies an actual node's link (or the local dummy's link when removing the first node).
- `return dummy.next` returns the possibly updated head to the caller.
- This assumes a valid LC 19 input and dynamically allocated list nodes. Do not use `delete` on an automatic object.

## 11. Applying this to LC 143: Reorder List

```cpp
ListNode* mergeList(ListNode* l1, ListNode* l2) {
    if (!l2) return l1;

    l1->next = mergeList(l2, l1->next);
    return l1;
}
```

In LC 143, this merge is called with the first half having either the same number of nodes as the second half or one extra node. Under that precondition, the base case is safe.

For an alternating merge of arbitrary disjoint list lengths, use both base cases:

```cpp
ListNode* mergeList(ListNode* l1, ListNode* l2) {
    if (!l1) return l2;
    if (!l2) return l1;

    l1->next = mergeList(l2, l1->next);
    return l1;
}
```

When reordering the list:

```cpp
ListNode* otherHead = slow->next;
slow->next = nullptr;

otherHead = reverseList(otherHead);
mergeList(head, otherHead);
```

- Capture the return of `reverseList()` because reversing changes which node is the head of the second half.
- The return of `mergeList()` can be ignored in this particular problem because the first node of the original list remains the first node of the result.
- Both helpers can change node links through pointers passed by value.

## 12. Quick self-check

Try answering before looking at the results.

```cpp
ListNode a(10);
ListNode b(20);
ListNode* p = &a;
ListNode* q = p;

q->val = 30;         // Q1: What is p->val?
q = &b;              // Q2: What is p->val now? What is q->val?
ListNode*& r = p;
r = &b;              // Q3: What is p->val now?
```

Answers:

1. `30`: q and p initially point to the same node.
2. `p->val` is `30`, and `q->val` is `20`: reassigning q does not reassign p.
3. `20`: r is a reference to p, so reassigning r also reassigns p.

## Final cheat sheet

- A **pointer** stores an address.
- **Copying a pointer** copies the address, not the object.
- **Dereferencing** a pointer accesses the object it points to.
- **Passing a pointer by value** allows modification of the pointed-to object, but not reassignment of the caller's pointer.
- **Passing a pointer by reference** also allows reassignment of the caller's pointer.
- Use `&object` when the function expects a pointer but you have an object.
- Pass an existing pointer directly when the function expects that pointer type.
- Use `&pointer` when the function expects a pointer to a pointer.
- Capture a returned head when an operation changes which node is first.
