#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* Mohammad Ibrahim Ahmed Zaid
 * 1221265
 * sec:3
 */
//**********************AVL*************************
typedef struct AVLnode *AVL ;

struct AVLnode
{
    char word[30];
    AVL Left;
    AVL Right;
    int count;
    int Height; //Balance information
};

AVL MakeEmpty(AVL T )
{
    if( T != NULL )
    {
        MakeEmpty( T->Left );
        MakeEmpty( T->Right );
        free( T );
    }
    return NULL;
}

AVL Find(char str[], AVL T )
{
    if( T == NULL )
        return NULL;
    if(strcmp(str, T->word)==-1 )
        return Find( str, T->Left );
    else if( strcmp(str, T->word)==1 )
        return Find( str, T->Right );
    else
        return T;
}

AVL FindMin(AVL T )
{
    if( T == NULL )
        return NULL;
    else if( T->Left == NULL )
        return T;
    else
        return FindMin( T->Left );
}

AVL FindMax(AVL T )
{
    if( T != NULL )
        while( T->Right != NULL )
            T = T->Right;

    return T;
}

/* START: fig4_36.txt */
int Height(AVL P )
{
    if( P == NULL )
        return -1;
    else
        return P->Height;
}
/* END */

int Max( int Lhs, int Rhs )
{
    return Lhs > Rhs ? Lhs : Rhs;
}

/* START: fig4_39.txt */
/* This function can be called only if K2 has a left child */
/* Perform a rotate between a node (K2) and its left child */
/* Update heights, then return new root */

AVL SingleRotateWithLeft(AVL K2 )
{
    AVL  K1;

    K1 = K2->Left;
    K2->Left = K1->Right;
    K1->Right = K2;

    K2->Height = Max( Height( K2->Left ), Height( K2->Right ) ) + 1;
    K1->Height = Max( Height( K1->Left ), K2->Height ) + 1;

    return K1;  /* New root */
}


/* This function can be called only if K1 has a right child */
/* Perform a rotate between a node (K1) and its right child */
/* Update heights, then return new root */

AVL SingleRotateWithRight(AVL K1 )
{
    AVL K2;

    K2 = K1->Right;
    K1->Right = K2->Left;
    K2->Left = K1;

    K1->Height = Max( Height( K1->Left ), Height( K1->Right ) ) + 1;
    K2->Height = Max( Height( K2->Right ), K1->Height ) + 1;

    return K2;  /* New root */
}

/* START: fig4_41.txt */
/* This function can be called only if K3 has a left */
/* child and K3's left child has a right child */
/* Do the left-right double rotation */
/* Update heights, then return new root */

AVL DoubleRotateWithLeft(AVL K3 )
{
    /* Rotate between K1 and K2 */
    K3->Left = SingleRotateWithRight( K3->Left );

    /* Rotate between K3 and K2 */
    return SingleRotateWithLeft( K3 );
}
/* END */

/* This function can be called only if K1 has a right */
/* child and K1's right child has a left child */
/* Do the right-left double rotation */
/* Update heights, then return new root */

AVL DoubleRotateWithRight(AVL K1 )
{
    /* Rotate between K3 and K2 */
    K1->Right = SingleRotateWithLeft( K1->Right );

    /* Rotate between K1 and K2 */
    return SingleRotateWithRight( K1 );
}


/* START: fig4_37.txt */
AVL insert(char str[], AVL T )
{
    strlwr(str);

    if( T == NULL )
    {
        /* Create and return a one-node tree */
        T =(AVL) malloc( sizeof( struct AVLnode ) );
        if( T == NULL )
            printf( "Out of space!!!" );
        else
        {
            strcpy(T->word, str);
            T->count = 1;
            T->Height = 0;
            T->Left = T->Right = NULL;
        }
    }
    else if(strcmp(str, T->word) == -1 )
    {
        T->Left = insert( str, T->Left );
        if( Height( T->Left ) - Height( T->Right ) == 2 )
            if( strcmp(str,T->Left->word) ==-1 )
                T = SingleRotateWithLeft( T );
            else
                T = DoubleRotateWithLeft( T );
    }
    else if( strcmp(str,T->word)==1 )
    {
        T->Right = insert( str, T->Right );
        if( Height( T->Right ) - Height( T->Left ) == 2 )
            if( strcmp(str,T->Right->word) == 1 )
                T = SingleRotateWithRight( T );
            else
                T = DoubleRotateWithRight( T );
    } else
        T->count++;
    /* Else X is in the tree already; we'll add 1 to the counter */

    T->Height = Max( Height( T->Left ), Height( T->Right ) ) + 1;
    return T;
}
/* END */

//in-order print to see the elements
void PrintInOrder(AVL t)
{
    if( t != NULL)
    {
        PrintInOrder( t->Left );
        printf("%s, count: %d, Height: %d\n", t->word, t->count, t->Height);

        PrintInOrder( t->Right );
    }
}


AVL Delete(char str[], AVL T ) {
    strlwr(str);
    AVL TmpCell;
    if (T == NULL)
        printf("Element not found");
    else if (strcmp(str, T->word) == -1 ) { /* Go left */
        int max = Max(Height(T->Right), Height(T->Left));
        T->Left = Delete(str, T->Left);
        if(Height(T->Right) < max && Height(T->Left) != max)// is the right  bigger than left (if yes we dont touch the hight of t, if not we decrees it
            T->Height--;                                           // and the hight of child we delete from it should be changed after deletion

        if( Height( T->Right ) - Height( T->Left ) == 2 )
            if( Height(T->Right->Right) >= Height(T->Right->Left) )
                T = SingleRotateWithRight( T );
            else
                T = DoubleRotateWithRight( T );
    }
    else if (strcmp(str, T->word) == 1 ){/* Go right */
        int max = Max(Height(T->Right), Height(T->Left));
        T->Right = Delete(str, T->Right);
        if(Height(T->Left) < max && Height(T->Right) != max)// is the left  bigger than Right (if yes we dont touch the hight of t, if not we decrees it
            T->Height--;                                          // and the hight of child we delete from it should be changed after deletion

        if( Height( T->Left ) - Height( T->Right ) == 2 )
            if(Height(T->Left->Left) >= Height(T->Left->Right) )
                T = SingleRotateWithLeft( T );
            else
                T = DoubleRotateWithLeft( T );
    }
    else /* Found element to be deleted */
    if (T->Left && T->Right)
/* Two children */
    {
/* Replace with smallest in right subtree */

        if(T->count ==1) {
            TmpCell = FindMax(T->Left);
            strcpy(T->word, TmpCell->word);

            int max = Max(Height(T->Right), Height(T->Left));
            T->Left = Delete(T->word, T->Left);
            if (Height(T->Right) < max && Height(T->Left) !=
                                          max)// is the right  bigger than left (if yes we dont touch the hight of t, if not we decrees it
                T->Height--;

            if (Height(T->Right) - Height(T->Left) == 2)
                if (Height(T->Right->Right) >= Height(T->Right->Left))
                    T = SingleRotateWithRight(T);
                else
                    T = DoubleRotateWithRight(T);
        } else
            T->count--;

    }
    else /* One or zero children */
    {
        TmpCell = T;
        if( T->Left == NULL )
/* Also handles 0 children */
            T = T->Right;
        else if( T->Right == NULL )
            T = T->Left;
        if(TmpCell->count == 1)
        free( TmpCell );
        else
            TmpCell->count--;
    }
    return T;
}
//((((((((((((((((((((((((((((((((END OF AVL TREE )))))))))))))))))))))))))))))))))))))))))))))))))
struct hashNode
{
    char word[30];
    int count;
    struct hashNode* next;
};
typedef struct hashNode* Hash;

Hash MakeEmptyHash(struct hashNode* L){


    L = (Hash)malloc(sizeof(struct hashNode));

    if(L == NULL)
        printf("Out of memory!\n");

    L->next = NULL;
    L->count=0;

    return L;
}



int hash(char *key, int TableSize) {
     long long hashValue = 0;
    while (*key != '\0') {
        hashValue = (hashValue << 5) + *key++;
    }
    return (hashValue % TableSize);
}


void printMenu();
AVL loadAndCreateAvl(AVL tree, int *count);
AVL insertFromUser(AVL tree);
AVL deleteFromUser(AVL tree);
int firstPrime(int num);
int isNotPrime(int num);
void createHash(AVL tree, Hash array[], int size);
void insertTOHash(char word[],int count,Hash array[], int size);
void insertHash(Hash array[], int size);
void DeleteHash(Hash array[], int size);
void searchHash(Hash array[], int size);
void wordStatistics(Hash array[], int size);
void uniqueWord(Hash array[], int size);
void mostFrequent(Hash array[], int size);
void repeatedMoreThan(Hash array[], int size);
AVL switchThetree(AVL T);
void post(AVL T, int *flag);
int main() {
    AVL t;
    int number=0;
   // loading first
    int op;
    do {
        printMenu();
        printf("please enter the operation\n");
        scanf("%d", &op);
        getchar();
        if(op!=1)
            printf("\nyou need to load first\n");
    } while (op != 1);



    t = loadAndCreateAvl(t, &number);
    const int size = firstPrime(number);
    Hash table[size];


    while (op != 10){


        switch (op) {
            case 1:printf("\nyou load it\n");
                break;
            case 2: t= insertFromUser(t);
                break;
            case 3:t= deleteFromUser(t);
                break;
            case 4:PrintInOrder(t);
                printf("\n");
                break;
            case 5:{
                for (int i = 0; i < size; ++i) {
                    table[i]= MakeEmptyHash(NULL);
                }
                createHash(t,table,size);
            }
                break;
            case 6: insertHash(table,size);
                break;
            case 7: DeleteHash(table,size);
                break;
            case 8: searchHash(table,size);
                break;
            case 9:wordStatistics(table,size);
                break;
            case 10:printf("\nexit...");
                break;

            default:
                printf("not available");
        }

        printMenu();
        printf("please enter the operation\n");
        scanf("%d", &op);
        getchar();

    }

    //post(t);
    PrintInOrder(t);





    return 0;
}
void printMenu(){
    printf("1-Load data from the file and Create the AVL tree\n");
    printf("2-Insert a word to the AVL tree.\n");
    printf("3-Delete a word from the AVL tree\n");
    printf("4-Print the words as sorted in the AVL tree\n");
    printf("5-Create the Hash Table\n");
    printf("6-Insert a word to the Hash table\n");
    printf("7-Delete a word from the hash table\n");
    printf("8-Search for a word in the hash table and print its frequency\n");
    printf("9-Print words statistics\n");
    printf("10-Exit the application\n");
}

AVL loadAndCreateAvl(AVL tree, int *count){
    tree=NULL;
    //open the file
    FILE *in;
    in= fopen("input.txt","r");
    // read a complete line
    char line[50];
    //loop for each line
    while (fgets(line,50,in) != NULL){
        line[strlen(line)-1]=NULL;
        // split the word
        char *ptr = strtok(line, " ");
        //make it small
        strlwr(ptr);
        //loop for each word
        while (ptr != NULL){
          char *right=ptr;
           //check if right

           int isRight=1;
            while (*right != NULL){
                if(*right < 'a' || *right > 'z')
                    isRight=0;

                right++;
            }

            if(isRight) {
                (*count)++;
                tree = insert(ptr, tree);
            }

            ptr= strtok(NULL," ");
        }



    }

    return tree;
}

AVL insertFromUser(AVL tree){
char word[20];
    printf("\nplease enter the word\n");
    scanf("%s",word);
    strlwr(word);
    tree= insert(word,tree);

    return tree;
}

AVL deleteFromUser(AVL tree){
    char word[20];
    printf("\nplease enter the word\n");
    scanf("%s",word);
    strlwr(word);
    tree= Delete(word,tree);

    return tree;
}
int firstPrime(int num){
    num*=2;
    while (isNotPrime(num))
        num++;

    return num;
}

int isNotPrime(int num){

    for (int i = 2; i < num; ++i) {
        if(num%i==0)
            return 1;
    }

    return 0;

}

void createHash(AVL tree, Hash array[], int size){

    if( tree != NULL)
    {
        createHash( tree->Left , array, size);
        insertTOHash(tree->word,tree->count,array,size);
        createHash( tree->Right, array, size );
    }



}

void insertTOHash(char word[],int count,Hash array[], int size){
    int key= hash(word,size);
// find the right place
   Hash p = array[key];
    while (p->next != NULL && strcmp(word,p->next->word)!=0)
        p=p->next;
// making new node
   if(p->next==NULL)
   {
       Hash new;
       new = (Hash)malloc(sizeof(struct hashNode));

       if(new == NULL)
           printf("Out of memory!\n");

       new->next=NULL;
       p->next=new;
       new->count=count;
       strcpy(new->word,word);

   } else {// there is another node with same name by mistake(not important)
       p=p->next;
       p->count++;
   }
}

void insertHash(Hash array[], int size) {
    char word[20];
    printf("\nplease enter a word\n");
    scanf("%s", word);
    strlwr(word);
    char *right = word;
    //check if right
    int isRight = 1;
    while (*right != NULL) {
        if (*right < 'a' || *right > 'z')
            isRight = 0;

        right++;
    }

    if (isRight) {

        int key = hash(&word[0], size);
        Hash p = array[key];
        while (p->next != NULL && strcmp(word, p->next->word) != 0)
            p = p->next;

        if (p->next == NULL) {
            Hash new;
            new = (Hash) malloc(sizeof(struct hashNode));

            if (new == NULL)
                printf("Out of memory!\n");

            new->next = NULL;
            p->next = new;
            new->count = 1;
            strcpy(new->word, word);

        } else {
            p=p->next;
            p->count++;
        }

    } else
        printf("wrong word, not alphabetical\n");
}

void DeleteHash(Hash array[], int size){
// read word
    char word[20];
    printf("\nplease enter a word\n");
    scanf("%s", word);
    strlwr(word);

    char *right = word;
    //check if right
    int isRight = 1;
    while (*right != NULL) {
        if (*right < 'a' || *right > 'z')
            isRight = 0;

        right++;
    }

    if(isRight) {
        int key = hash(&word[0], size);
        Hash p = array[key];
        Hash temp = p;
        //find it
        while (p->next != NULL && strcmp(word, p->next->word) != 0) {
            temp = p;
            p = p->next;
        }

        if (p->next == NULL)// not found
            printf("NOT found, can not delete\n");
        else {
            p = p->next;

            if (p->count == 1) {
                temp->next = p->next;
                free(p);
            } else
                p->count--;
        }

    } else
        printf("wrong word, not alphabetical\n");

}

void searchHash(Hash array[], int size){
  // read word
    char word[20];
    printf("\nplease enter a word\n");
    scanf("%s", word);
    strlwr(word);
    int key= hash(&word[0],size);
    Hash p = array[key];
    // find the word
    while (p->next != NULL && strcmp(word,p->next->word)!=0)
        p=p->next;


    if(p->next==NULL)// not found
        printf("NOT found in hash table\n");
    else{
        p=p->next;
        printf("\n%s, %d\n", p->word,p->count);
    }

}

void wordStatistics(Hash array[], int size){
    uniqueWord(array, size);
    mostFrequent(array,size);
    repeatedMoreThan(array,size);
}

void uniqueWord(Hash array[], int size){
    printf("\n**************unique word***********\n");
    int count=0;
    for (int i = 0; i < size; ++i) {
    Hash p = array[i];
        while (p != NULL){
            if(p->count == 1) {
                printf("word : %s , count: %d  \n", p->word, p->count);
                count++;
            }
            p=p->next;
        }

    }
    printf("\n count is : %d\n", count);
}

void mostFrequent(Hash array[], int size){
    printf("\n**************most frequent word***********\n");
    Hash max= MakeEmptyHash(max);
    max->count=0;
    for (int i = 0; i < size; ++i) {
        Hash p = array[i]->next;
        while (p != NULL){
            if(p->count > max->count) {
                max->count=p->count;
                strcpy(max->word, p->word);
            }
            p=p->next;
        }

    }
     if(max->count != 0)
    printf("\nmax frequent is : %s , %d\n", max->word, max->count);
     else // if there is just one word in table the count will be 1
         printf("\nempty table");

    free(max);
}

void repeatedMoreThan(Hash array[], int size){
    printf("\n**************repeated more than***********\n");
    int moreThan;
    int thereIs=0;
    printf("please enter the number\n");
    scanf("%d", &moreThan);
    getchar();
    for (int i = 0; i < size; ++i) {
        Hash p = array[i]->next;
        while (p != NULL) {
            if (p->count > moreThan){
                thereIs=1;
                printf("word : %s , count: %d  \n", p->word, p->count);
        }
            p=p->next;
        }

    }

    if(!thereIs)
        printf("no word with this frequency\n");

}


AVL switchThetree(AVL T){
    AVL temp=T->Left;
    T->Left=T->Right;
    T->Right=temp;

}
void post(AVL T, int *flag){
    if(T==NULL)
        return;


    post(T->Left, flag);
    post(T->Right, flag);
    switchThetree(T);

}

