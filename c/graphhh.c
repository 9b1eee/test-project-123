r


#include <stdio.h>
#include <stdlib.h>

struct Graph {
    struct Vertex *first;
    int count;
};

struct Vertex {
    int id, InDeg, OutDeg, Marked;
    struct Vertex *next;
    struct Arc *first;
};

struct Arc {
    int weight;
    struct Arc *next;
    struct Vertex *dst;
};

struct Graph *CreateGraph() {
    struct Graph *n = (struct Graph *)malloc(sizeof(struct Graph));
    if (n == NULL) {
        perror("Failed to allocate memory for Graph");
        exit(EXIT_FAILURE);
    }
    n->first = NULL;
    n->count = 0;
    return n;
}

struct Vertex *CreateVertex(int id) {
    struct Vertex *n = (struct Vertex *)malloc(sizeof(struct Vertex));
    if (n == NULL) {
        perror("Failed to allocate memory for Vertex");
        exit(EXIT_FAILURE);
    }
    n->InDeg = n->OutDeg = 0;
    n->next = NULL;
    n->first = NULL;
    n->id = id;
    n->Marked = 0; // Initialize Marked to 0
    return n;
}

struct Arc *CreateArc(int weight) {
    struct Arc *n = (struct Arc *)malloc(sizeof(struct Arc));
    if (n == NULL) {
        perror("Failed to allocate memory for Arc");
        exit(EXIT_FAILURE);
    }
    n->next = NULL;
    n->dst = NULL;
    n->weight = weight;
    return n;
}

struct Vertex *FindVertex(struct Graph *g, int x) {
    if (g == NULL || g->first == NULL)
        return NULL;
    struct Vertex *t = g->first;
    while (t != NULL && t->id != x)
        t = t->next;
    return t; // Either returns NULL or the node.
}

void AddVertex(struct Graph *g, int id) {
    struct Vertex *t = NULL, *a = NULL;
    if (g == NULL) {
        printf("No graph found.\n");
        return;
    }
    t = FindVertex(g, id);
    if (t) {
        printf("Element already present.\n");
        return;
    }
    a = CreateVertex(id);
    if (g->first == NULL || id < g->first->id) {
        a->next = g->first;
        g->first = a;
        g->count += 1;
        return;
    }
    t = g->first;
    while (t->next != NULL && t->next->id < id)
        t = t->next;
    a->next = t->next;
    t->next = a;
    g->count += 1;
}

void AddArc(struct Graph *g, int src, int dst, int weight) {
    struct Arc *a = NULL, *t = NULL;
    struct Vertex *s = NULL, *d = NULL;
    if (g == NULL || g->first == NULL) // if no graph or no vertex
        return;
    s = FindVertex(g, src);
    if (s == NULL) // source is not there
        return;
    d = FindVertex(g, dst);
    if (d == NULL) // destination is not there.
        return;
    a = CreateArc(weight);
    a->dst = d; // Set the destination vertex for the arc
    s->OutDeg += 1;
    d->InDeg += 1;

    t = s->first;
    if (t == NULL || weight < t->weight) {
        a->next = t;
        s->first = a;
        return;
    }
    while (t->next != NULL && t->next->weight < weight)
        t = t->next;
    a->next = t->next;
    t->next = a;
}

void DeleteArc(struct Graph *g, int src, int dst, int weight) {
    struct Arc *a = NULL, *t = NULL;
    struct Vertex *s = NULL, *d = NULL;
    if (g == NULL || g->first == NULL) // if no graph or no vertex
        return;
    s = FindVertex(g, src);
    if (s == NULL) // source is not there
        return;
    d = FindVertex(g, dst);
    if (d == NULL) // destination is not there.
        return;

    if (s->first != NULL && s->first->dst == d && s->first->weight == weight) {
        a = s->first;
        s->first = a->next;
        free(a);
        s->OutDeg -= 1;
        d->InDeg -= 1;
        return;
    }

    t = s->first;
    while (t != NULL && t->next != NULL) {
        if (t->next->dst == d && t->next->weight == weight) {
            a = t->next;
            t->next = a->next;
            free(a);
            s->OutDeg -= 1;
            d->InDeg -= 1;
            return;
        }
        t = t->next;
    }
}

void DeleteVertex(struct Graph *g, int id) {
    struct Vertex *current_v = g->first;
    struct Vertex *prev_v = NULL;
    struct Arc *current_a = NULL;
    struct Arc *temp_a = NULL;

    if (g == NULL || g->first == NULL)
        return;

    // Find the vertex to be deleted
    while (current_v != NULL && current_v->id != id) {
        prev_v = current_v;
        current_v = current_v->next;
    }

    if (current_v == NULL) {
        printf("Vertex with id %d not found.\n", id);
        return;
    }

    // Delete outgoing arcs from the vertex
    current_a = current_v->first;
    while (current_a != NULL) {
        current_a->dst->InDeg -= 1;
        temp_a = current_a;
        current_a = current_a->next;
        free(temp_a);
    }

    // Update the linked list of vertices
    if (prev_v == NULL) {
        g->first = current_v->next;
    } else {
        prev_v->next = current_v->next;
    }
    g->count -= 1;

    // Delete incoming arcs to the vertex from other vertices
    struct Vertex *iter_v = g->first;
    while (iter_v != NULL) {
        struct Arc *iter_a = iter_v->first;
        struct Arc *prev_a = NULL;
        while (iter_a != NULL) {
            if (iter_a->dst == current_v) {
                iter_v->OutDeg -= 1;
                if (prev_a == NULL) {
                    iter_v->first = iter_a->next;
                    free(iter_a);
                    iter_a = iter_v->first;
                } else {
                    prev_a->next = iter_a->next;
                    free(iter_a);
                    iter_a = prev_a->next;
                }
            } else {
                prev_a = iter_a;
                iter_a = iter_a->next;
            }
        }
        iter_v = iter_v->next;
    }

    // Free the deleted vertex
    free(current_v);
}

// Helper function to print the graph for debugging
void PrintGraph(struct Graph *g) {
    if (g == NULL || g->first == NULL) {
        printf("Graph is empty.\n");
        return;
    }
    struct Vertex *v = g->first;
    while (v != NULL) {
        printf("Vertex %d (In: %d, Out: %d):\n", v->id, v->InDeg, v->OutDeg);
        struct Arc *a = v->first;
        while (a != NULL) {
            printf("  -> %d (weight: %d)\n", a->dst->id, a->weight);
            a = a->next;
        }
        v = v->next;
    }
}
struct Node
    {
     struct Vertex * v;
     struct Node * next;
    };
struct Node* CreateNode(struct Vertex * v)
    {
        struct Node *n=NULL;
        n=(struct Node *)malloc(sizeof(struct Node));
        n->v=v;
        n->next=NULL;
        return n;
    }
int IsFull(struct Node *h)
    {
     struct Node *n =NULL;
     n=(struct Node *)malloc(sizeof(struct Node));
     if(n==NULL)
        return 1;
     free(n);
     return 0;
    }
int IsEmpty(struct Node *h)
    {
     if(h==NULL)
        return 1;
     return 0;
    }
struct Node * Push(struct Node *h, struct Vertex *v)
    {
     struct Node * n=NULL;
     if(IsFull(h))
        {
         printf("Stack Overflow\n");
         return h;
        }
     n=CreateNode(v);
     n->next=h;
     return n;
    }
struct Vertex *pop(struct Node **h)
    {
     if(IsEmpty(*h))
        {
         printf("Stack Underflow\n");
         return NULL;
        }
     struct Node *t=*h;
     struct Vertex *k =(*h)->v;
     *h=(*h)->next;
     free(t);
     return k;
    }
void DFS(struct Graph * graph)
    {
     if(graph==NULL)
        {
         printf("There is no graph at all.");
         return;
        }
     if(graph->first==NULL)
        {
         printf("There are no vertices");
         return;
        }
     struct Vertex * t=graph->first,*d=NULL;
     struct Arc * i=NULL;
     struct Node * stack=NULL;
     while(t!=NULL)
        {if(t->Marked==0)
            {t->Marked=1;
            stack=Push(stack,t);
            }
         while(!IsEmpty(stack))
            {
            d=pop(&stack);
            printf("%d",d->id);
            i=d->first;
            while(i!=NULL)
                {
                 if(i->dst->Marked==0)
                    {stack=Push(stack,i->dst);
                    i->dst->Marked=1;
                    }
                 i=i->next;
                }
            }
         t=t->next;
        }   
     t=graph->first;
     while(t!=NULL)//reseting all the vertices to unmarked after DFS.
        {
         t->Marked=0;
         t=t->next;
        }
    }
/*struct QNode
    {
     struct Vertex *v;
     struct QNode * next;
    };
struct Queue
    {
     struct QNode *front,*rear;
    };

struct QNode * CreateNode(struct Vertex *v)
    {
     struct QNode * n= NULL;
     n=(struct QNode *)malloc(sizeof(struct QNode));
     n->next=n;
     n->v=v;
     return n;
    }
struct Queue * CreateQueue()
    {
     struct Queue *q=NULL;
     q= (struct Queue *)malloc(sizeof(struct Queue));
     q->front=NULL;
     q->rear=NULL;
     return q;
    }
int QIsEmpty(struct Queue *q)
    {
     if(q->front==NULL)
        return 1;
     return 0;
    }
void EnQueue(struct Queue * q,struct Vertex *v)
    {
     struct QNode *n=CreateNode(v);
     if(q->front==NULL)
        {
         q->front=n;
         q->rear=n;
         return;
        } 
     q->rear->next=n;
     q->rear=n;
    }
struct Vertex * DeQueue(struct Queue *q)
    {
     struct QNode *t=NULL;
     struct Vertex * k= NULL;
     if(q->front==NULL)
        {
         printf("Empty Queue\n");
         return NULL;
        }
     if(q->front==q->rear)
        {
         k=q->front->v;
         free(q->front);
         q->front=q->rear=NULL;
         return k;
        }
     t=q->front;
     q->front=t->next;
     k=t->v;
     free(t);
     return k;
    }
void BFS(struct Graph * graph)
    {
     if(graph==NULL)
        {
         printf("There is no graph at all.");
         return;
        }
     if(graph->first==NULL)
        {
         printf("There are no vertices");
         return;
        }
     struct Vertex * t=graph->first,*d=NULL;
     struct Arc * i=NULL;
     struct Queue * q=NULL;
     while(t!=NULL)
        {
         if(t->Marked==0)
            {
             t->Marked=1;
             EnQueue(q,t);
            }
         while(!QIsEmpty(q))
            {
             
            }
        }

    }*/
int main() {
    struct Graph *graph = CreateGraph();

    AddVertex(graph, 1);
    AddVertex(graph, 2);
    AddVertex(graph, 3);
    AddVertex(graph, 4);
    AddVertex(graph,5);
    AddVertex(graph, 6);
    AddVertex(graph, 7);
    AddVertex(graph, 8);
    AddVertex(graph, 9);
    AddArc(graph, 1, 2, 1);
    AddArc(graph, 2,3,1);
    AddArc(graph, 2, 9,1);
    AddArc(graph, 3, 9,1);
    AddArc(graph, 3, 4, 1);
    AddArc(graph, 4,9,1);
    AddArc(graph, 3,5,1);
    AddArc(graph, 5,7,1);
    AddArc(graph, 5,6,1);
    AddArc(graph, 6,7,1);
    AddArc(graph, 7,8,1);
     // Adding another arc from 1 to 2

    DFS(graph);
}

g_graph.c
Displaying g_graph.c.

