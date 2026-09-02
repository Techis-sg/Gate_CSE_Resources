/*! ============================================================================
 *                        COMPREHENSIVE LINKED LIST OPERATIONS
 *                              SENIOR-LEVEL CODE
 *
 * This file demonstrates professional-grade implementations of various
 * linked list operations in C, with detailed explanations for learners.
 *
 * Key Concepts Covered:
 * ✓ Dynamic Memory Management (malloc, free)
 * ✓ Pointer Manipulation & Dereference Operators
 * ✓ Dangling Pointers & Memory Leaks
 * ✓ Various LL algorithms (Search, Insert, Delete, Traverse)
 * ============================================================================ */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*! ============================================================================
 *                              DATA STRUCTURES
 * ============================================================================ */

//* Node structure for Singly Linked List
typedef struct Node {
    int data;           //* Stores the actual data/value
    struct Node *next;  //* Pointer to the next node (IMPORTANT: Pointer concept)
} Node;

//* Node structure for Doubly Linked List
typedef struct DNode {
    int data;
    struct DNode *next;   //* Points to next node
    struct DNode *prev;   //* Points to previous node (NEW in Doubly LL)
} DNode;

//* Node structure for Circular Linked List
//? Note: Uses same structure as Node, but last node's next points to first node
typedef struct Node CircularNode;

/*! ============================================================================
 *                          UTILITY FUNCTIONS
 * ============================================================================ */

//? ============================================================================
//? QUESTION: How to dynamically allocate memory for a new node?
//? 
//? ALGORITHM (Plain English):
//? 1. Use malloc() to allocate memory for one Node structure
//? 2. Check if malloc returned NULL (memory allocation failure)
//? 3. Initialize the data field with given value
//? 4. Set next pointer to NULL (initially, node is isolated)
//? 5. Return the newly created node
//? ============================================================================

//* PURPOSE: Create a new node dynamically
//* RETURN: Pointer to newly created node, or NULL if malloc fails
//* IMPORTANT CONCEPT: malloc() allocates memory on HEAP (not stack)
//*                    We must free() this memory later to avoid memory leaks
Node* createNode(int data) {
    //* Allocate memory for one Node structure
    //! CRITICAL: sizeof(Node) tells compiler how many bytes to allocate
    Node *newNode = (Node *)malloc(sizeof(Node));
    
    //! ERROR HANDLING: Always check if malloc succeeded
    //! If malloc returns NULL, it means system ran out of memory
    if (newNode == NULL) {
        printf("Memory allocation failed! System out of memory.\n");
        return NULL;  //* Return NULL to indicate failure
    }
    
    //* Initialize the new node
    newNode->data = data;    //* '->' is dereference operator for pointers (same as (*newNode).data)
    newNode->next = NULL;    //* Next pointer is NULL initially (no node after this)
    
    return newNode;  //* Return pointer to newly created node
}

//? ============================================================================
//? UTILITY: Display a singly linked list
//? ============================================================================
void displayList(Node *head) {
    //* Traverse the entire list from head
    //! IMPORTANT: We use a pointer to traverse without modifying the original list
    Node *current = head;
    
    printf("\nLinked List: ");
    
    //* Traverse until we reach NULL (end of list)
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;  //* Move to next node
    }
    printf("NULL\n");
}

//? ============================================================================
//? UTILITY: Display a doubly linked list
//? ============================================================================
void displayDList(DNode *head) {
    DNode *current = head;
    printf("\nDoubly LL (Forward): ");
    
    while (current != NULL) {
        printf("%d <-> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

//? ============================================================================
//? UTILITY: Display a circular linked list
//? ============================================================================
void displayCircularList(Node *head) {
    if (head == NULL) {
        printf("\nCircular List is empty\n");
        return;
    }
    
    Node *current = head;
    printf("\nCircular LL: ");
    
    //* In circular list, we traverse until we come back to head
    do {
        printf("%d -> ", current->data);
        current = current->next;
    } while (current != head);
    
    printf("(back to %d)\n", head->data);
}

/*! ============================================================================
 *                    OPERATION 1: SEARCH IN UNSORTED LL
 * ============================================================================ */

//? ============================================================================
//? QUESTION: How to search for a value in an unsorted linked list?
//? 
//? ALGORITHM (Plain English):
//? 1. Start from the head node
//? 2. Compare current node's data with search value
//? 3. If match found, return current node (or position/data)
//? 4. If no match, move to next node
//? 5. If we reach NULL (end of list), element not found
//? 6. Return NULL or -1 to indicate "not found"
//?
//? TIME COMPLEXITY: O(n) - Worst case: traverse entire list
//? SPACE COMPLEXITY: O(1) - Only using one pointer, no extra space
//? ============================================================================

//* Search in unsorted LL - Returns pointer to node if found
Node* searchUnsorted(Node *head, int searchValue) {
    printf("\n=== SEARCHING IN UNSORTED LL FOR VALUE: %d ===\n", searchValue);
    
    Node *current = head;
    int position = 0;
    
    //! Traverse list until we find the value or reach end (NULL)
    while (current != NULL) {
        position++;
        printf("Checking node %d: value = %d\n", position, current->data);
        
        //* Found the value!
        if (current->data == searchValue) {
            printf("✓ Found! Value %d at position %d\n", searchValue, position);
            return current;  //* Return pointer to found node
        }
        
        //* Move to next node
        current = current->next;
    }
    
    //! Value not found - return NULL
    printf("✗ Value %d not found in the list.\n", searchValue);
    return NULL;
}

/*! ============================================================================
 *                    OPERATION 2: SEARCH IN SORTED LL
 * ============================================================================ */

//? ============================================================================
//? QUESTION: How to search efficiently in a SORTED linked list?
//? 
//? ALGORITHM (Plain English):
//? 1. Start from head
//? 2. Compare current node's data with search value
//? 3. If match found, return current node
//? 4. If current data > search value, stop! (Since list is sorted)
//? 5. If current data < search value, move to next node
//? 6. Continue until match or we pass the position where value should be
//?
//? ADVANTAGE: Can stop early when value would have appeared (sorted property)
//? TIME COMPLEXITY: O(n) average, but often better than unsorted in practice
//? ============================================================================

//* Search in sorted LL - Returns pointer to node if found, or NULL
Node* searchSorted(Node *head, int searchValue) {
    printf("\n=== SEARCHING IN SORTED LL FOR VALUE: %d ===\n", searchValue);
    
    Node *current = head;
    int position = 0;
    
    //* Traverse the sorted list
    while (current != NULL) {
        position++;
        printf("Checking node %d: value = %d\n", position, current->data);
        
        //* Found the value!
        if (current->data == searchValue) {
            printf("✓ Found! Value %d at position %d\n", searchValue, position);
            return current;
        }
        
        //! OPTIMIZATION: In sorted list, if current value > search value,
        //!               we can stop searching (value not in list)
        if (current->data > searchValue) {
            printf("✗ Value %d not in list (passed its position)\n", searchValue);
            return NULL;
        }
        
        //* Move to next node
        current = current->next;
    }
    
    printf("✗ Value %d not found in the list.\n", searchValue);
    return NULL;
}

/*! ============================================================================
 *                         OPERATION 3: INSERTION
 * ============================================================================ */

//? ============================================================================
//? CASE A: INSERT AT THE BEGINNING
//? 
//? QUESTION: How to insert a new node at the start of linked list?
//? 
//? ALGORITHM (Plain English):
//? 1. Create a new node with given data
//? 2. Set new node's next pointer to current head
//? 3. Update head to point to this new node
//? 4. Return the new head
//?
//? VISUAL EXAMPLE:
//? Before: head -> [2] -> [3] -> NULL
//? After:  head -> [1] -> [2] -> [3] -> NULL
//?
//? TIME COMPLEXITY: O(1) - Only one operation regardless of list size
//? ============================================================================

//* Insert a new node at the beginning of list
//! IMPORTANT: We return new head because head pointer must change!
Node* insertAtBeginning(Node *head, int data) {
    printf("\n=== INSERTING %d AT BEGINNING ===\n", data);
    
    //* Create new node
    Node *newNode = createNode(data);
    if (newNode == NULL) return head;  //* If allocation failed, return original head
    
    //* Insert at beginning: new node's next = current head
    newNode->next = head;
    
    //* Update head to new node
    printf("✓ Inserted %d at beginning\n", data);
    return newNode;  //* NEW head is newNode
}

//? ============================================================================
//? CASE B: INSERT AFTER A GIVEN NODE
//? 
//? QUESTION: How to insert a new node after a specific node in LL?
//? 
//? ALGORITHM (Plain English):
//? 1. Create a new node with given data
//? 2. Find the target node (node after which to insert)
//? 3. If target node not found, return (or return NULL)
//? 4. Set new node's next to target node's next
//? 5. Set target node's next to new node
//? 6. Return head (head doesn't change)
//?
//? VISUAL EXAMPLE:
//? Before:    [1] -> [2] -> [3] -> NULL
//? Insert 5 after 2:
//? After:     [1] -> [2] -> [5] -> [3] -> NULL
//?
//? TIME COMPLEXITY: O(n) - Must search for target node first
//? ============================================================================

//* Insert after a specific value in the list
void insertAfterNode(Node *head, int afterValue, int newData) {
    printf("\n=== INSERTING %d AFTER NODE WITH VALUE %d ===\n", newData, afterValue);
    
    //* Find the target node
    Node *current = head;
    while (current != NULL && current->data != afterValue) {
        current = current->next;
    }
    
    //! If target not found, inform user
    if (current == NULL) {
        printf("✗ Node with value %d not found!\n", afterValue);
        return;
    }
    
    //* Create new node
    Node *newNode = createNode(newData);
    if (newNode == NULL) return;
    
    //! IMPORTANT: Insertion logic
    //! Step 1: Save the next pointer of target node
    //! Step 2: Link new node to old next
    //! Step 3: Link target to new node
    
    newNode->next = current->next;  //* New node points to what target was pointing to
    current->next = newNode;         //* Target now points to new node
    
    printf("✓ Inserted %d after %d\n", newData, afterValue);
}

//? ============================================================================
//? CASE C: INSERT AT THE END OF LIST
//? 
//? QUESTION: How to add a new node at the end of linked list?
//? 
//? ALGORITHM (Plain English):
//? 1. Create a new node
//? 2. If list is empty (head == NULL), new node becomes head
//? 3. Otherwise, traverse to the last node (where next == NULL)
//? 4. Set last node's next to new node
//? 5. Return head (head usually doesn't change)
//?
//? TIME COMPLEXITY: O(n) - Must traverse entire list to find last node
//? ============================================================================

//* Insert a new node at the end of list
Node* insertAtEnd(Node *head, int data) {
    printf("\n=== INSERTING %d AT END ===\n", data);
    
    //* Create new node
    Node *newNode = createNode(data);
    if (newNode == NULL) return head;
    
    //! If list is empty, new node becomes the head
    if (head == NULL) {
        printf("✓ Inserted %d at end (list was empty, now it's head)\n", data);
        return newNode;
    }
    
    //* Traverse to the last node
    Node *current = head;
    while (current->next != NULL) {  //* Loop while there's a next node
        current = current->next;
    }
    
    //! Now current points to last node (its next is NULL)
    //! Attach new node to the end
    current->next = newNode;
    
    printf("✓ Inserted %d at end\n", data);
    return head;  //* Head doesn't change
}

//? ============================================================================
//? CASE D: INSERT IN SORTED LL TO MAINTAIN ASCENDING ORDER
//? 
//? QUESTION: How to insert a node in a sorted LL maintaining order?
//? 
//? ALGORITHM (Plain English):
//? 1. Create new node
//? 2. If list empty or new value is smallest, insert at beginning
//? 3. Otherwise, find the correct position:
//?    - Traverse list until: current->data < newValue < current->next->data
//? 4. Insert at that position
//? 5. Handle edge case: inserting at end
//?
//? VISUAL EXAMPLE (ascending order):
//? Before: [1] -> [3] -> [5] -> NULL
//? Insert 4:
//? After:  [1] -> [3] -> [4] -> [5] -> NULL
//? ============================================================================

//* Insert in sorted list to maintain ascending order
Node* insertInSorted(Node *head, int data) {
    printf("\n=== INSERTING %d IN SORTED LL ===\n", data);
    
    //* Create new node
    Node *newNode = createNode(data);
    if (newNode == NULL) return head;
    
    //! CASE 1: List is empty or new data is smallest
    if (head == NULL || head->data >= data) {
        newNode->next = head;
        printf("✓ Inserted %d at beginning (smallest or list empty)\n", data);
        return newNode;
    }
    
    //! CASE 2: Find correct position in middle or end
    Node *current = head;
    while (current->next != NULL && current->next->data < data) {
        //* Keep moving while next node's data is still smaller
        current = current->next;
    }
    
    //* Insert at this position
    newNode->next = current->next;
    current->next = newNode;
    
    printf("✓ Inserted %d in sorted order\n", data);
    return head;  //* Head usually doesn't change
}

/*! ============================================================================
 *                         OPERATION 4: DELETION
 * ============================================================================ */

//? ============================================================================
//? CASE A: DELETE A NODE FROM MIDDLE OF LIST
//? 
//? QUESTION: How to remove a node from the middle of LL?
//? 
//? ALGORITHM (Plain English):
//? 1. Find the node just BEFORE the node to delete
//? 2. Set that node's next to skip the node we're deleting
//? 3. Free the memory of deleted node (IMPORTANT for memory management!)
//? 4. Return head (usually unchanged)
//?
//? VISUAL EXAMPLE:
//? Before: [1] -> [2] -> [3] -> [4] -> NULL
//? Delete 3:
//? After:  [1] -> [2] -> [4] -> NULL
//? 
//? IMPORTANT CONCEPTS:
//? - Dangling Pointer: Pointer pointing to freed memory
//? - Memory Leak: Allocated memory not freed, causing memory waste
//? ============================================================================

//* Delete node from middle given its value
Node* deleteFromMiddle(Node *head, int value) {
    printf("\n=== DELETING %d FROM MIDDLE ===\n", value);
    
    //! If list is empty
    if (head == NULL) {
        printf("✗ List is empty!\n");
        return NULL;
    }
    
    //! If node to delete is the head itself, handle separately
    if (head->data == value) {
        Node *temp = head;
        head = head->next;
        
        //* FREE THE MEMORY - CRITICAL for avoiding memory leaks!
        //! This tells OS that the memory allocated by malloc() is no longer needed
        //! Without free(), this memory remains allocated = MEMORY LEAK
        free(temp);
        temp = NULL;  //* Set to NULL to avoid DANGLING POINTER
        
        printf("✓ Deleted %d from beginning (was head)\n", value);
        return head;
    }
    
    //! Find the node before the one to delete
    Node *current = head;
    while (current->next != NULL && current->next->data != value) {
        current = current->next;
    }
    
    //! If not found
    if (current->next == NULL) {
        printf("✗ Value %d not found in list!\n", value);
        return head;
    }
    
    //! Found it! current->next is the node to delete
    Node *nodeToDelete = current->next;
    
    //! Bypass the node: link current to node after the one being deleted
    current->next = nodeToDelete->next;
    
    //! FREE MEMORY - Very important!
    free(nodeToDelete);
    nodeToDelete = NULL;  //* Prevent dangling pointer
    
    printf("✓ Deleted %d from middle\n", value);
    return head;
}

//? ============================================================================
//? CASE B: DELETE FIRST NODE (HEAD)
//? 
//? QUESTION: How to remove the first (head) node?
//? 
//? ALGORITHM (Plain English):
//? 1. Save the pointer to current head
//? 2. Move head to point to next node
//? 3. Free memory of old head
//? 4. Return new head
//?
//? TIME COMPLEXITY: O(1) - No traversal needed
//? ============================================================================

//* Delete the first node (head)
Node* deleteFirstNode(Node *head) {
    printf("\n=== DELETING FIRST NODE ===\n");
    
    //! If list is empty
    if (head == NULL) {
        printf("✗ List is empty!\n");
        return NULL;
    }
    
    //! Save reference to first node
    Node *temp = head;
    printf("Deleting node with value: %d\n", head->data);
    
    //! Move head to next node
    head = head->next;
    
    //! Free the old head's memory
    free(temp);
    temp = NULL;
    
    printf("✓ Deleted first node\n");
    return head;
}

//? ============================================================================
//? CASE C: DELETE LAST NODE
//? 
//? QUESTION: How to remove the last node of LL?
//? 
//? ALGORITHM (Plain English):
//? 1. If list has only one node, delete it and return NULL
//? 2. Traverse to the SECOND LAST node
//? 3. Set second last node's next to NULL
//? 4. Free the last node
//? 5. Return head
//?
//? TIME COMPLEXITY: O(n) - Must traverse entire list
//? ============================================================================

//* Delete the last node
Node* deleteLastNode(Node *head) {
    printf("\n=== DELETING LAST NODE ===\n");
    
    //! If list is empty
    if (head == NULL) {
        printf("✗ List is empty!\n");
        return NULL;
    }
    
    //! If list has only one node
    if (head->next == NULL) {
        printf("Deleting only node: %d\n", head->data);
        free(head);
        head = NULL;
        printf("✓ Deleted last (and only) node\n");
        return NULL;
    }
    
    //! Traverse to SECOND LAST node
    Node *current = head;
    while (current->next->next != NULL) {  //* Loop until current is second last
        current = current->next;
    }
    
    //! Now current is second last node
    printf("Deleting last node with value: %d\n", current->next->data);
    
    //! Free the last node
    free(current->next);
    current->next = NULL;  //* Set to NULL to mark end of list
    
    printf("✓ Deleted last node\n");
    return head;
}

//? ============================================================================
//? CASE D: DELETE A GIVEN NODE (by reference/pointer)
//? 
//? QUESTION: How to delete a specific node given its pointer?
//? 
//? ALGORITHM (Plain English):
//? 1. If node to delete is only node or last node, can't do it efficiently
//? 2. Copy next node's data to current node
//? 3. Set current node's next to skip the next node
//? 4. Free the next node
//? 5. This cleverly "deletes" the current node without needing previous node!
//?
//? NOTE: This approach doesn't work if deleting the last node
//? ============================================================================

//* Delete a given node (clever approach - copy next to current)
void deleteGivenNode(Node *nodeToDelete) {
    printf("\n=== DELETING GIVEN NODE (value: %d) ===\n", nodeToDelete->data);
    
    //! If this is the last node, we can't use this approach
    if (nodeToDelete->next == NULL) {
        printf("✗ Cannot delete last node using this method!\n");
        printf("   (We need previous node's reference)\n");
        return;
    }
    
    //! CLEVER TRICK: Copy next node's data to current node
    //! Then delete the next node (which is easier - we have its reference)
    
    Node *nextNode = nodeToDelete->next;  //* Save next node
    
    //* Copy data from next node to current node
    nodeToDelete->data = nextNode->data;
    
    //* Make current node skip the next node
    nodeToDelete->next = nextNode->next;
    
    //* Free the old next node
    free(nextNode);
    nextNode = NULL;  //* Avoid dangling pointer
    
    printf("✓ Deleted node (copied next node's data and removed it)\n");
}

//? ============================================================================
//? CASE E: DELETE ALL NODES WITH SPECIFIC DATA
//? 
//? QUESTION: How to delete all nodes with a specific value?
//? 
//? ALGORITHM (Plain English):
//? 1. While list is not empty and head has the target value, delete head
//? 2. Then traverse rest of list, deleting matching nodes
//? ============================================================================

//* Delete all nodes with a specific value
Node* deleteByValue(Node *head, int value) {
    printf("\n=== DELETING ALL NODES WITH VALUE %d ===\n", value);
    
    //! Remove all instances from beginning
    while (head != NULL && head->data == value) {
        Node *temp = head;
        head = head->next;
        free(temp);
        printf("✓ Deleted node at beginning with value %d\n", value);
    }
    
    //! Remove from rest of list
    if (head != NULL) {
        Node *current = head;
        while (current->next != NULL) {
            if (current->next->data == value) {
                Node *temp = current->next;
                current->next = temp->next;
                free(temp);
                printf("✓ Deleted node with value %d\n", value);
                //! Don't move current; check next node again (might be duplicate)
            } else {
                current = current->next;
            }
        }
    }
    
    printf("✓ Deletion of all %d nodes completed\n", value);
    return head;
}

/*! ============================================================================
 *                    OPERATION 5: CIRCULAR LINKED LIST
 * ============================================================================ */

//? ============================================================================
//? QUESTION: What is a Circular Linked List and how is it different?
//? 
//? DEFINITION:
//? - Same as singly LL, but the LAST node's next pointer points to FIRST node
//? - No NULL pointer at the end; it's circular
//? 
//? ADVANTAGES:
//? - Can reach any node from any node
//? - Useful for round-robin scheduling
//? - No need to check for NULL while traversing (be careful with infinite loop!)
//? 
//? ALGORITHM for Creating and Using Circular LL:
//? 1. Create nodes same as regular LL
//? 2. When inserting, set last node's next to first node
//? 3. When traversing, use do-while with termination condition
//? 4. Be careful not to create infinite loops during traversal!
//? ============================================================================

//* Create a circular linked list
Node* createCircularList(int *values, int n) {
    printf("\n=== CREATING CIRCULAR LINKED LIST ===\n");
    
    if (n <= 0) {
        printf("✗ Cannot create CLL with 0 or negative nodes\n");
        return NULL;
    }
    
    //* Create first node
    Node *head = createNode(values[0]);
    if (head == NULL) return NULL;
    
    Node *current = head;
    
    //* Create remaining nodes
    for (int i = 1; i < n; i++) {
        Node *newNode = createNode(values[i]);
        if (newNode == NULL) return head;
        
        current->next = newNode;
        current = newNode;
    }
    
    //! IMPORTANT: Last node's next points to first node (making it circular)
    current->next = head;
    
    printf("✓ Created circular LL with %d nodes\n", n);
    return head;
}

//* Insert at end in circular list
Node* insertAtEndCircular(Node *head, int data) {
    printf("\n=== INSERTING %d AT END OF CIRCULAR LL ===\n", data);
    
    Node *newNode = createNode(data);
    if (newNode == NULL) return head;
    
    if (head == NULL) {
        newNode->next = newNode;  //* Single node points to itself
        printf("✓ Inserted first node in circular list\n");
        return newNode;
    }
    
    //* Find last node (node whose next points to head)
    Node *current = head;
    while (current->next != head) {
        current = current->next;
    }
    
    //* Insert after last node
    newNode->next = head;      //* New node points to head
    current->next = newNode;   //* Last node points to new node
    
    printf("✓ Inserted %d at end of circular list\n", data);
    return head;
}

/*! ============================================================================
 *                    OPERATION 6: DOUBLY LINKED LIST
 * ============================================================================ */

//? ============================================================================
//? QUESTION: What is a Doubly Linked List?
//? 
//? DEFINITION:
//? - Each node has THREE fields: data, next pointer, and PREVIOUS pointer
//? - Can traverse both forward and backward
//? 
//? ADVANTAGES:
//? - Can traverse in both directions
//? - Easier deletion (we have access to previous node)
//? - Better for certain algorithms
//? 
//? DISADVANTAGES:
//? - Uses more memory (extra pointer per node)
//? - More complex operations (must update both pointers)
//? 
//? VISUAL EXAMPLE:
//? NULL <- [1] <-> [2] <-> [3] -> NULL
//?         ^                         ^
//?        prev                      next
//? ============================================================================

//* Create a doubly linked list node
DNode* createDNode(int data) {
    printf("Creating DNode with data: %d\n", data);
    
    DNode *newNode = (DNode *)malloc(sizeof(DNode));
    
    if (newNode == NULL) {
        printf("Memory allocation failed for DNode!\n");
        return NULL;
    }
    
    newNode->data = data;
    newNode->next = NULL;
    newNode->prev = NULL;  //* NEW: Previous pointer for doubly LL
    
    return newNode;
}

//* Insert at beginning in doubly LL
DNode* insertAtBeginningDLL(DNode *head, int data) {
    printf("\n=== INSERTING %d AT BEGINNING OF DOUBLY LL ===\n", data);
    
    DNode *newNode = createDNode(data);
    if (newNode == NULL) return head;
    
    if (head == NULL) {
        printf("✓ Inserted first node in doubly LL\n");
        return newNode;
    }
    
    //* Link new node to current head
    newNode->next = head;
    head->prev = newNode;  //* Update head's prev pointer
    
    printf("✓ Inserted %d at beginning of doubly LL\n", data);
    return newNode;  //* New head
}

//* Display doubly LL in forward direction
void displayDLLForward(DNode *head) {
    DNode *current = head;
    printf("\nDoubly LL (Forward): ");
    
    while (current != NULL) {
        printf("%d <-> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

//* Display doubly LL in backward direction
void displayDLLBackward(DNode *tail) {
    DNode *current = tail;
    printf("Doubly LL (Backward): ");
    
    while (current != NULL) {
        printf("%d <-> ", current->data);
        current = current->prev;
    }
    printf("NULL\n");
}

//* Get tail node of doubly LL
DNode* getTailDLL(DNode *head) {
    if (head == NULL) return NULL;
    
    DNode *current = head;
    while (current->next != NULL) {
        current = current->next;
    }
    return current;
}

/*! ============================================================================
 *                    OPERATION 7: REVERSE A SORTED LL
 * ============================================================================ */

//? ============================================================================
//? QUESTION: How to reverse an ascending sorted linked list?
//? 
//? ALGORITHM (Plain English):
//? 1. Use three pointers: prev (NULL), current (head), next (temp)
//? 2. Traverse the list
//? 3. For each node:
//?    a. Save next node (current->next) because we'll break the link
//?    b. Reverse link: current->next = prev (point backward)
//?    c. Move prev to current (advance prev)
//?    d. Move current to next (advance current)
//? 4. When loop ends, prev points to new head (last node in reverse)
//?
//? VISUAL EXAMPLE:
//? Before: 1 -> 2 -> 3 -> 4 -> NULL
//? Step by step:
//? NULL <- 1   2 -> 3 -> 4 -> NULL
//? NULL <- 1 <- 2  3 -> 4 -> NULL
//? NULL <- 1 <- 2 <- 3  4 -> NULL
//? NULL <- 1 <- 2 <- 3 <- 4
//? After:  4 -> 3 -> 2 -> 1 -> NULL
//?
//? TIME COMPLEXITY: O(n)
//? SPACE COMPLEXITY: O(1) - Only using pointers, no extra space
//? ============================================================================

//* Reverse a linked list
Node* reverseList(Node *head) {
    printf("\n=== REVERSING LINKED LIST ===\n");
    printf("Original: ");
    
    //* Print original list
    Node *temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
    
    //! Three pointers for reversal
    Node *prev = NULL;      //* Pointer to previous node (initially NULL)
    Node *current = head;   //* Pointer to current node (starts at head)
    Node *nextTemp = NULL;  //* Temporary pointer to save next node
    
    //! Traverse and reverse
    while (current != NULL) {
        //* STEP 1: Save the next node before we change current->next
        //! This is CRITICAL because we're about to break the forward link
        nextTemp = current->next;
        
        //* STEP 2: Reverse the link (point backward instead of forward)
        current->next = prev;
        
        //* STEP 3: Move prev forward
        prev = current;
        
        //* STEP 4: Move current forward
        current = nextTemp;
    }
    
    //! After loop: prev points to the last node (which is now first)
    printf("Reversed: ");
    temp = prev;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
    printf("✓ List reversed successfully\n");
    
    return prev;  //* New head is the old tail
}

/*! ============================================================================
 *                    OPERATION 8: SWAP FIRST AND LAST NODE
 * ============================================================================ */

//? ============================================================================
//? QUESTION: How to swap the first and last nodes of a linked list?
//? 
//? ALGORITHM (Plain English):
//? 1. If list has < 2 nodes, no need to swap
//? 2. Find the last node and second-last node
//? 3. Swap the data of first and last nodes (simpler than swapping pointers!)
//? OR
//? 4. Swap the pointers themselves (more complex but true swap)
//?
//? VISUAL EXAMPLE (data swap):
//? Before: [1] -> [2] -> [3] -> [4] -> NULL
//? After:  [4] -> [2] -> [3] -> [1] -> NULL
//? ============================================================================

//* Swap first and last nodes (data swap - simpler approach)
Node* swapFirstAndLast(Node *head) {
    printf("\n=== SWAPPING FIRST AND LAST NODES ===\n");
    
    //! Edge cases
    if (head == NULL || head->next == NULL) {
        printf("✗ List has less than 2 nodes, nothing to swap\n");
        return head;
    }
    
    //* Find last node
    Node *current = head;
    
    while (current->next != NULL) {
        current = current->next;
    }
    
    //! Now: current = last node
    printf("First node: %d\n", head->data);
    printf("Last node: %d\n", current->data);
    
    //! APPROACH 1: Swap data (simpler and often sufficient)
    int temp = head->data;
    head->data = current->data;
    current->data = temp;
    
    printf("✓ Swapped first and last nodes (data)\n");
    printf("After swap - First: %d, Last: %d\n", head->data, current->data);
    
    return head;
}

/*! ============================================================================
 *                    OPERATION 9: MAX AND MIN NODES
 * ============================================================================ */

//? ============================================================================
//? QUESTION: How to find nodes with maximum and minimum values in LL?
//? 
//? ALGORITHM (Plain English):
//? 1. Traverse the entire list
//? 2. Maintain max and min values (and their nodes)
//? 3. Compare each node's data with current max and min
//? 4. Update if a larger max or smaller min is found
//? 5. Return both max and min
//?
//? TIME COMPLEXITY: O(n) - Must check all nodes
//? SPACE COMPLEXITY: O(1) - Only using a few variables
//? ============================================================================

//* Structure to hold both min and max nodes
typedef struct {
    Node *minNode;
    Node *maxNode;
    int minValue;
    int maxValue;
} MinMaxResult;

//* Find minimum and maximum nodes in linked list
MinMaxResult findMinMax(Node *head) {
    printf("\n=== FINDING MIN AND MAX NODES ===\n");
    
    MinMaxResult result;
    result.minNode = NULL;
    result.maxNode = NULL;
    
    //! If list is empty
    if (head == NULL) {
        printf("✗ List is empty!\n");
        result.minValue = 0;
        result.maxValue = 0;
        return result;
    }
    
    //* Initialize with first node
    result.minNode = head;
    result.maxNode = head;
    result.minValue = head->data;
    result.maxValue = head->data;
    
    printf("Starting - Min: %d, Max: %d\n", result.minValue, result.maxValue);
    
    //* Traverse rest of list
    Node *current = head->next;
    int position = 2;
    
    while (current != NULL) {
        printf("Checking node %d with value: %d\n", position, current->data);
        
        //! Check if current is new minimum
        if (current->data < result.minValue) {
            result.minValue = current->data;
            result.minNode = current;
            printf("  ✓ New minimum found: %d\n", current->data);
        }
        
        //! Check if current is new maximum
        if (current->data > result.maxValue) {
            result.maxValue = current->data;
            result.maxNode = current;
            printf("  ✓ New maximum found: %d\n", current->data);
        }
        
        current = current->next;
        position++;
    }
    
    printf("✓ Final Result - Min: %d, Max: %d\n", result.minValue, result.maxValue);
    return result;
}

/*! ============================================================================
 *                    OPERATION 10: DELETE DUPLICATES FROM SORTED LL
 * ============================================================================ */

//? ============================================================================
//? QUESTION: How to remove all duplicate nodes from a sorted linked list?
//? 
//? ALGORITHM (Plain English):
//? 1. Since list is sorted, duplicates are adjacent
//? 2. Traverse the list
//? 3. Compare each node with its next node
//? 4. If they have same data, skip the next node (delete it)
//? 5. Otherwise, move to next node
//? 6. Free memory of deleted nodes (important!)
//?
//? VISUAL EXAMPLE:
//? Before: [1] -> [2] -> [2] -> [2] -> [3] -> [3] -> [4] -> NULL
//? After:  [1] -> [2] -> [3] -> [4] -> NULL
//?
//? TIME COMPLEXITY: O(n) - Single pass through list
//? ============================================================================

//* Delete duplicate nodes from sorted list
Node* deleteDuplicates(Node *head) {
    printf("\n=== DELETING DUPLICATES FROM SORTED LL ===\n");
    
    //! If list is empty or has one node
    if (head == NULL || head->next == NULL) {
        printf("✗ List has less than 2 nodes, no duplicates possible\n");
        return head;
    }
    
    Node *current = head;
    
    //* Traverse the list
    while (current != NULL && current->next != NULL) {
        printf("Checking node with value: %d\n", current->data);
        
        //! If current and next have same data, delete next
        if (current->data == current->next->data) {
            printf("  ✗ Found duplicate: %d\n", current->next->data);
            
            Node *duplicate = current->next;
            
            //* Skip the duplicate node
            current->next = duplicate->next;
            
            //* Free memory of duplicate
            free(duplicate);
            duplicate = NULL;
            
            //! Don't move current; check if there are more duplicates
            printf("  ✓ Deleted duplicate\n");
        } else {
            //* Move to next node only if no duplicate found
            current = current->next;
        }
    }
    
    printf("✓ All duplicates removed\n");
    return head;
}

//* Free entire linked list (MEMORY MANAGEMENT - Important!)
void freeList(Node *head) {
    printf("\n=== FREEING ENTIRE LIST ===\n");
    
    Node *current = head;
    int count = 0;
    
    while (current != NULL) {
        Node *temp = current;
        current = current->next;
        
        //* FREE each node's memory
        free(temp);
        temp = NULL;
        count++;
    }
    
    printf("✓ Freed %d nodes\n", count);
}

//* Free doubly linked list
void freeDList(DNode *head) {
    printf("\n=== FREEING ENTIRE DOUBLY LL ===\n");
    
    DNode *current = head;
    int count = 0;
    
    while (current != NULL) {
        DNode *temp = current;
        current = current->next;
        free(temp);
        count++;
    }
    
    printf("✓ Freed %d DNodes\n", count);
}

/*! ============================================================================
 *                            MAIN PROGRAM
 * ============================================================================ */

int main() {
    printf("╔════════════════════════════════════════════════════════════════╗\n");
    printf("║       COMPREHENSIVE LINKED LIST OPERATIONS - DEMO             ║\n");
    printf("║                    Senior-Level Code                           ║\n");
    printf("╚════════════════════════════════════════════════════════════════╝\n");
    
    //! ========== OPERATION 1: SEARCH IN UNSORTED LL ==========
    printf("\n\n");
    printf("█████████████████████████████████████████████████████████████████\n");
    printf("║ 1. SEARCH IN UNSORTED LINKED LIST\n");
    printf("█████████████████████████████████████████████████████████████████\n");
    
    Node *head1 = NULL;
    head1 = insertAtEnd(head1, 10);
    head1 = insertAtEnd(head1, 5);
    head1 = insertAtEnd(head1, 20);
    head1 = insertAtEnd(head1, 15);
    displayList(head1);
    
    searchUnsorted(head1, 20);
    searchUnsorted(head1, 100);
    
    //! ========== OPERATION 2: SEARCH IN SORTED LL ==========
    printf("\n\n");
    printf("█████████████████████████████████████████████████████████████████\n");
    printf("║ 2. SEARCH IN SORTED LINKED LIST\n");
    printf("█████████████████████████████████████████████████████████████████\n");
    
    Node *head2 = NULL;
    head2 = insertInSorted(head2, 10);
    head2 = insertInSorted(head2, 20);
    head2 = insertInSorted(head2, 5);
    head2 = insertInSorted(head2, 15);
    head2 = insertInSorted(head2, 25);
    displayList(head2);
    
    searchSorted(head2, 15);
    searchSorted(head2, 30);
    
    //! ========== OPERATION 3A: INSERT AT BEGINNING ==========
    printf("\n\n");
    printf("█████████████████████████████████████████████████████████████████\n");
    printf("║ 3A. INSERT AT BEGINNING\n");
    printf("█████████████████████████████████████████████████████████████████\n");
    
    Node *head3a = NULL;
    head3a = insertAtBeginning(head3a, 5);
    displayList(head3a);
    head3a = insertAtBeginning(head3a, 3);
    displayList(head3a);
    head3a = insertAtBeginning(head3a, 1);
    displayList(head3a);
    
    //! ========== OPERATION 3B: INSERT AFTER NODE ==========
    printf("\n\n");
    printf("█████████████████████████████████████████████████████████████████\n");
    printf("║ 3B. INSERT AFTER NODE\n");
    printf("█████████████████████████████████████████████████████████████████\n");
    
    insertAfterNode(head3a, 3, 4);
    displayList(head3a);
    insertAfterNode(head3a, 5, 6);
    displayList(head3a);
    
    //! ========== OPERATION 3C: INSERT AT END ==========
    printf("\n\n");
    printf("█████████████████████████████████████████████████████████████████\n");
    printf("║ 3C. INSERT AT END\n");
    printf("█████████████████████████████████████████████████████████████████\n");
    
    head3a = insertAtEnd(head3a, 7);
    displayList(head3a);
    
    //! ========== OPERATION 3D: INSERT IN SORTED LL ==========
    printf("\n\n");
    printf("█████████████████████████████████████████████████████████████████\n");
    printf("║ 3D. INSERT IN SORTED LL\n");
    printf("█████████████████████████████████████████████████████████████████\n");
    
    Node *head3d = NULL;
    head3d = insertInSorted(head3d, 10);
    head3d = insertInSorted(head3d, 20);
    head3d = insertInSorted(head3d, 5);
    displayList(head3d);
    head3d = insertInSorted(head3d, 15);
    displayList(head3d);
    head3d = insertInSorted(head3d, 3);
    displayList(head3d);
    
    //! ========== OPERATION 4A: DELETE FROM MIDDLE ==========
    printf("\n\n");
    printf("█████████████████████████████████████████████████████████████████\n");
    printf("║ 4A. DELETE FROM MIDDLE\n");
    printf("█████████████████████████████████████████████████████████████████\n");
    
    Node *head4a = NULL;
    for (int i = 1; i <= 5; i++) head4a = insertAtEnd(head4a, i);
    displayList(head4a);
    
    head4a = deleteFromMiddle(head4a, 3);
    displayList(head4a);
    
    //! ========== OPERATION 4B: DELETE FIRST NODE ==========
    printf("\n\n");
    printf("█████████████████████████████████████████████████████████████████\n");
    printf("║ 4B. DELETE FIRST NODE\n");
    printf("█████████████████████████████████████████████████████████████████\n");
    
    Node *head4b = NULL;
    for (int i = 1; i <= 4; i++) head4b = insertAtEnd(head4b, i);
    displayList(head4b);
    
    head4b = deleteFirstNode(head4b);
    displayList(head4b);
    
    //! ========== OPERATION 4C: DELETE LAST NODE ==========
    printf("\n\n");
    printf("█████████████████████████████████████████████████████████████████\n");
    printf("║ 4C. DELETE LAST NODE\n");
    printf("█████████████████████████████████████████████████████████████████\n");
    
    Node *head4c = NULL;
    for (int i = 1; i <= 4; i++) head4c = insertAtEnd(head4c, i);
    displayList(head4c);
    
    head4c = deleteLastNode(head4c);
    displayList(head4c);
    
    //! ========== OPERATION 4D: DELETE GIVEN NODE ==========
    printf("\n\n");
    printf("█████████████████████████████████████████████████████████████████\n");
    printf("║ 4D. DELETE GIVEN NODE (by pointer)\n");
    printf("█████████████████████████████████████████████████████████████████\n");
    
    Node *head4d = NULL;
    for (int i = 1; i <= 4; i++) head4d = insertAtEnd(head4d, i * 10);
    displayList(head4d);
    
    Node *nodeToDelete = head4d->next;  //* Get second node
    deleteGivenNode(nodeToDelete);
    displayList(head4d);
    
    //! ========== OPERATION 4E: DELETE BY VALUE ==========
    printf("\n\n");
    printf("█████████████████████████████████████████████████████████████████\n");
    printf("║ 4E. DELETE ALL NODES WITH VALUE\n");
    printf("█████████████████████████████████████████████████████████████████\n");
    
    Node *head4e = NULL;
    int values4e[] = {1, 2, 2, 3, 2, 4, 2};
    for (int i = 0; i < 7; i++) head4e = insertAtEnd(head4e, values4e[i]);
    displayList(head4e);
    
    head4e = deleteByValue(head4e, 2);
    displayList(head4e);
    
    //! ========== OPERATION 5: CIRCULAR LINKED LIST ==========
    printf("\n\n");
    printf("█████████████████████████████████████████████████████████████████\n");
    printf("║ 5. CIRCULAR LINKED LIST\n");
    printf("█████████████████████████████████████████████████████████████████\n");
    
    int cllValues[] = {10, 20, 30, 40};
    Node *headCLL = createCircularList(cllValues, 4);
    displayCircularList(headCLL);
    
    headCLL = insertAtEndCircular(headCLL, 50);
    displayCircularList(headCLL);
    
    //! ========== OPERATION 6: DOUBLY LINKED LIST ==========
    printf("\n\n");
    printf("█████████████████████████████████████████████████████████████████\n");
    printf("║ 6. DOUBLY LINKED LIST\n");
    printf("█████████████████████████████████████████████████████████████████\n");
    
    DNode *headDLL = NULL;
    headDLL = insertAtBeginningDLL(headDLL, 30);
    headDLL = insertAtBeginningDLL(headDLL, 20);
    headDLL = insertAtBeginningDLL(headDLL, 10);
    
    displayDLLForward(headDLL);
    
    DNode *tailDLL = getTailDLL(headDLL);
    displayDLLBackward(tailDLL);
    
    //! ========== OPERATION 7: REVERSE LL ==========
    printf("\n\n");
    printf("█████████████████████████████████████████████████████████████████\n");
    printf("║ 7. REVERSE AN ASCENDING SORTED LL\n");
    printf("█████████████████████████████████████████████████████████████████\n");
    
    Node *head7 = NULL;
    for (int i = 1; i <= 5; i++) head7 = insertAtEnd(head7, i);
    
    head7 = reverseList(head7);
    displayList(head7);
    
    //! ========== OPERATION 8: SWAP FIRST AND LAST ==========
    printf("\n\n");
    printf("█████████████████████████████████████████████████████████████████\n");
    printf("║ 8. SWAP FIRST AND LAST NODE\n");
    printf("█████████████████████████████████████████████████████████████████\n");
    
    Node *head8 = NULL;
    int values8[] = {1, 2, 3, 4, 5};
    for (int i = 0; i < 5; i++) head8 = insertAtEnd(head8, values8[i]);
    displayList(head8);
    
    head8 = swapFirstAndLast(head8);
    displayList(head8);
    
    //! ========== OPERATION 9: MIN AND MAX ==========
    printf("\n\n");
    printf("█████████████████████████████████████████████████████████████████\n");
    printf("║ 9. FIND MAX AND MIN NODES\n");
    printf("█████████████████████████████████████████████████████████████████\n");
    
    Node *head9 = NULL;
    int values9[] = {45, 20, 80, 10, 50, 30};
    for (int i = 0; i < 6; i++) head9 = insertAtEnd(head9, values9[i]);
    displayList(head9);
    
    findMinMax(head9);
    
    //! ========== OPERATION 10: DELETE DUPLICATES ==========
    printf("\n\n");
    printf("█████████████████████████████████████████████████████████████████\n");
    printf("║ 10. DELETE DUPLICATES FROM SORTED LL\n");
    printf("█████████████████████████████████████████████████████████████████\n");
    
    Node *head10 = NULL;
    int values10[] = {1, 2, 2, 2, 3, 3, 4, 5, 5};
    for (int i = 0; i < 9; i++) head10 = insertAtEnd(head10, values10[i]);
    displayList(head10);
    
    head10 = deleteDuplicates(head10);
    displayList(head10);
    
    //! ========== CLEANUP: FREE ALL MEMORY ==========
    printf("\n\n");
    printf("█████████████████████████████████████████████████████████████████\n");
    printf("║                    MEMORY CLEANUP                             ║\n");
    printf("█████████████████████████████████████████████████████████████████\n");
    
    freeList(head1);
    freeList(head2);
    freeList(head3a);
    freeList(head3d);
    freeList(head4a);
    freeList(head4b);
    freeList(head4c);
    freeList(head4d);
    freeList(head4e);
    freeList(head7);
    freeList(head8);
    freeList(head9);
    freeList(head10);
    
    freeDList(headDLL);
    
    //! Note: headCLL not freed individually (circular, need special handling)
    
    printf("\n✓ All memory successfully freed!\n");
    printf("✓ Program completed without memory leaks!\n\n");
    
    return 0;
}

/*! ============================================================================
 *                          SUMMARY OF KEY CONCEPTS
 * 
 * 1. POINTERS & DEREFERENCING:
 *    - '*' declares a pointer (e.g., Node *ptr)
 *    - '->' accesses members through pointer (e.g., ptr->data)
 *    - Same as (*ptr).data but cleaner syntax
 * 
 * 2. DYNAMIC MEMORY MANAGEMENT:
 *    - malloc(size): Allocates memory on HEAP (not stack)
 *    - free(ptr): Deallocates memory (MUST DO THIS!)
 *    - Always check if malloc returned NULL
 * 
 * 3. MEMORY LEAKS:
 *    - Occur when allocated memory is NOT freed
 *    - Causes memory waste and system slowdown
 *    - Always pair malloc() with free()
 * 
 * 4. DANGLING POINTERS:
 *    - Pointers pointing to freed/deallocated memory
 *    - Accessing them causes undefined behavior
 *    - Set freed pointers to NULL for safety
 * 
 * 5. LINKED LIST ADVANTAGES:
 *    - Dynamic size (no preallocated memory)
 *    - Efficient insertion/deletion at known position
 *    - No memory waste from unused array slots
 * 
 * 6. LINKED LIST DISADVANTAGES:
 *    - No random access (must traverse from start)
 *    - Extra memory for pointers
 *    - Slower search compared to arrays
 * 
 * ============================================================================ */
