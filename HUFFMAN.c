#include <stdio.h>
#include <stdlib.h>

struct tnode
{
    char letter;
    int freq;
    struct tnode *l;
    struct tnode *r;
};

struct snode
{
    struct tnode *add;
    struct snode *next;
};

struct tnode *createtnode(char letter, int freq)
{
    struct tnode *t = (struct tnode *)malloc(sizeof(struct tnode));
    t->letter = letter;
    t->freq = freq;
    t->l = NULL;
    t->r = NULL;
    return t;
}

struct snode *createsnode(struct tnode *t)
{
    struct snode *s = (struct snode *)malloc(sizeof(struct snode));
    s->add = t;
    s->next = NULL;
    return s;
}

struct snode *addletter(struct snode *head, char letter, int freq)
{
    struct tnode *t = createtnode(letter, freq);
    struct snode *s = createsnode(t);

    if (head == NULL || head->add->freq > freq)
    {
        s->next = head;
        return s;
    }

    struct snode *p = head;
    while (p->next != NULL && p->next->add->freq < freq)
    {
        p = p->next;
    }
    s->next = p->next;
    p->next = s;

    return head;
}

struct snode* addletter2(struct snode* head)
{
  if (head == NULL || head->next == NULL)
  {
        printf("Not enough nodes to merge.\n");
        return head;
  }

  // Extract first two nodes (smallest frequency nodes)
  struct snode *first = head;
  struct snode *second = head->next;

  // Create a new tree node with combined frequency
  struct tnode *new = createtnode('0', first->add->freq + second->add->freq);

 
  new->l = first->add;
  new->r = second->add;

  // Create a new snode for the new tree node
  struct snode *s = createsnode(new);

  
  head = second->next;

   if (head == NULL || head->add->freq >= new->freq)
  {
    s->next = head;
    head = s;
  }
  else
  {
    struct snode *p = head;
    while (p->next != NULL && p->next->add->freq < new->freq)
    {
      p = p->next;
    }
    s->next = p->next;
    p->next = s;
  }

  // Free memory for merged nodes (first & second)
  free(first);
  free(second);

  return head;
}


 void traverse(struct tnode *root)
{
    if (root == NULL)
        return;

    printf("The letter is %c and freq is %d \n", root->letter, root->freq);

    traverse(root->l);
    traverse(root->r);
}

void printletter(struct snode *head)
{
    struct snode *s = head;
    while (s != NULL)
    {
        printf("The head letter is %c and freq is %d \n", s->add->letter, s->add->freq);
        s = s->next;
    }

    printf("Traversing Huffman Tree:\n");
    if (head != NULL)
        traverse(head->add);
}

void decode(struct tnode *root, int arr[], int size)
{
    struct tnode *s = root;
    int i=0;

    for (i = 0; i < size; i++)//
    {
        if (arr[i] == 0)
            s = s->l;  // move left
        else if (arr[i] == 1)
            s= s->r;  // move right
        else
        {
            printf("Invalid input: %d\n", arr[i]);   
            continue;
        }

        //if character found
        if (s->l == NULL && s->r == NULL)
        {
            printf("%c", s->letter);
            s = root;  // Reset to root for next character
        }
    }

    printf("\n");  // Print newline after decoding
}

 int traversecheck(struct tnode* root, char target, char path[], int index)
{
    if (root == NULL)
        return 0;

    // If leaf node matches target character, terminate path with null character
    if (root->l == NULL && root->r == NULL && root->letter == target)
    {
        path[index] = '\0'; // Mark end of binary sequence
        return 1;  // Found the character
    }

    // Try left subtree
    if (root->l != NULL)
    {
        path[index] = '0';
        if (traversecheck(root->l, target, path, index + 1)) 
            return 1; // Return immediately if found
    }

    // Try right subtree
    if (root->r != NULL)
    {
        path[index] = '1';
        if (traversecheck(root->r, target, path, index + 1)) 
            return 1; // Return immediately if found
    }

    return 0; // Not found in this path, backtrack
}


// Function to encode a given string using Huffman encoding
void encode(struct tnode* root, char input[])
{
    int j = 0;
    char path[256]; // To store binary encoding for each character

    printf("Encoded String: ");
    while (input[j] != '\0') // Process each character in input
    {
        traversecheck(root, input[j], path, 0); // Get Huffman code for character
        int i = 0;
        while (path[i] != '\0') // Print Huffman code manually
        {
            printf("%c", path[i]);
            i++;
        }
        j++;
    }
    printf("\n");
}



void freeList(struct snode *head)
{
    while (head != NULL)
    {
        struct snode *temp = head;
        head = head->next;
        free(temp->add);
        free(temp);
    }
}

int main()
{
    struct snode *head = NULL;
    char letter;
    int val = 0, n = 0;

    printf("Enter the number of letters: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++)
    {
        printf("Enter letter and value: ");
        scanf(" %c %d", &letter, &val);
        head = addletter(head, letter, val);
    }

    while (head != NULL && head->next != NULL)
    {
        head = addletter2(head);
    }

    printletter(head);

    
    printf("Enter the number of bits in the encoded message: ");
    int size;
    scanf("%d", &size);

     int *encodedMessage = (int *)malloc(size * sizeof(int));  // allocate memory as we are decoding 

    printf("Enter the encoded message (0s and 1s separated by space): ");
    for (int i = 0; i < size; i++)
    {
        scanf("%d", &encodedMessage[i]);
    }

    printf("Decoded Message: ");
    decode(head->add, encodedMessage, size);
    
    free(encodedMessage); 
    // Encoding input
    printf("Enter the number of characters in the message to encode: ");
    int length;
    scanf("%d", &length);

    char *inputMessage = (char *)malloc((length + 1) * sizeof(char));  // Allocate memory for string

    printf("Enter the message to encode: ");
    scanf("%s", inputMessage);  // Read input string

    printf("Encoding string \"%s\":\n", inputMessage);
    encode(head->add, inputMessage);

    free(inputMessage);  // Free allocated memory for input message
    freeList(head);

    return 0;
}


 

