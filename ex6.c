#include "ex6.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

# define INT_BUFFER 128

//my defines
#define BULBASAUR_ID 1
#define CHARMANDER_ID 4
#define SQUIRTLE_ID 7
#define ATTACK_SCORE_FACTOR 1.5
#define HP_SCORE_FACTOR 1.2
#define POKEMONS_AMOUNT 151

// ================================================
// Basic struct definitions from ex6.h assumed:
//   PokemonData { int id; char *name; PokemonType TYPE; int hp; int attack; EvolutionStatus CAN_EVOLVE; }
//   PokemonNode { PokemonData* data; PokemonNode* left, *right; }
//   OwnerNode   { char* ownerName; PokemonNode* pokedexRoot; OwnerNode *next, *prev; }
//   OwnerNode* ownerHead;
//   const PokemonData pokedex[];
// ================================================

//given functions:
void trimWhitespace(char *str)
{
    // Remove leading spaces/tabs/\r
    int start = 0;
    while (str[start] == ' ' || str[start] == '\t' || str[start] == '\r')
        start++;

    if (start > 0)
    {
        int idx = 0;
        while (str[start])
            str[idx++] = str[start++];
        str[idx] = '\0';
    }

    // Remove trailing spaces/tabs/\r
    int len = (int)strlen(str);
    while (len > 0 && (str[len - 1] == ' ' || str[len - 1] == '\t' || str[len - 1] == '\r'))
    {
        str[--len] = '\0';
    }
}
char *myStrdup(const char *src)
{
    if (!src)
        return NULL;
    size_t len = strlen(src);
    char *dest = (char *)malloc(len + 1);
    if (!dest)
    {
        printf("Memory allocation failed in myStrdup.\n");
        return NULL;
    }
    strcpy(dest, src);
    return dest;
}
int readIntSafe(const char *prompt)
{
    char buffer[INT_BUFFER];
    int value;
    int success = 0;

    while (!success)
    {
        printf("%s", prompt);

        // If we fail to read, treat it as invalid
        if (!fgets(buffer, sizeof(buffer), stdin))
        {
            printf("Invalid input.\n");
            clearerr(stdin);
            continue;
        }

        // 1) Strip any trailing \r or \n
        //    so "123\r\n" becomes "123"
        size_t len = strlen(buffer);
        if (len > 0 && (buffer[len - 1] == '\n' || buffer[len - 1] == '\r'))
            buffer[--len] = '\0';
        if (len > 0 && (buffer[len - 1] == '\r' || buffer[len - 1] == '\n'))
            buffer[--len] = '\0';

        // 2) Check if empty after stripping
        if (len == 0)
        {
            printf("Invalid input.\n");
            continue;
        }

        // 3) Attempt to parse integer with strtol
        char *endptr;
        value = (int)strtol(buffer, &endptr, 10);

        // If endptr didn't point to the end => leftover chars => invalid
        // or if buffer was something non-numeric
        if (*endptr != '\0')
        {
            printf("Invalid input.\n");
        }
        else
        {
            // We got a valid integer
            success = 1;
        }
    }
    return value;
}
const char *getTypeName(PokemonType type)
{
    switch (type)
    {
    case GRASS:
        return "GRASS";
    case FIRE:
        return "FIRE";
    case WATER:
        return "WATER";
    case BUG:
        return "BUG";
    case NORMAL:
        return "NORMAL";
    case POISON:
        return "POISON";
    case ELECTRIC:
        return "ELECTRIC";
    case GROUND:
        return "GROUND";
    case FAIRY:
        return "FAIRY";
    case FIGHTING:
        return "FIGHTING";
    case PSYCHIC:
        return "PSYCHIC";
    case ROCK:
        return "ROCK";
    case GHOST:
        return "GHOST";
    case DRAGON:
        return "DRAGON";
    case ICE:
        return "ICE";
    default:
        return "UNKNOWN";
    }
}
char *getDynamicInput()
{
    char *input = NULL;
    size_t size = 0, capacity = 1;
    input = (char *)malloc(capacity);
    if (!input)
    {
        printf("Memory allocation failed.\n");
        return NULL;
    }

    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
        if (size + 1 >= capacity)
        {
            capacity *= 2;
            char *temp = (char *)realloc(input, capacity);
            if (!temp)
            {
                printf("Memory reallocation failed.\n");
                free(input);
                return NULL;
            }
            input = temp;
        }
        input[size++] = (char)c;
    }
    input[size] = '\0';

    // Trim any leading/trailing whitespace or carriage returns
    trimWhitespace(input);

    return input;
}
void printPokemonNode(PokemonNode *node)
{
    if (!node)
        return;
    printf("ID: %d, Name: %s, Type: %s, HP: %d, Attack: %d, Can Evolve: %s\n",
           node->data->id,
           node->data->name,
           getTypeName(node->data->TYPE),
           node->data->hp,
           node->data->attack,
           (node->data->CAN_EVOLVE == CAN_EVOLVE) ? "Yes" : "No");
}


//functions for the linked list:
OwnerNode *findOwnerByName(const char *name) {
    //in case of empty list:
    if(ownerHead == NULL)
        return NULL;
    //Separate treatment if it is at the top of the list
    if(ownerHead->next==ownerHead && strcmp(ownerHead->ownerName,name) == 0)
        return ownerHead;
    OwnerNode *cur=ownerHead;
    //Continue through the entire list until you return to the beginning.
    while(cur->next!=ownerHead) {
        //If we find the one we will return:
        if(strcmp(cur->ownerName,name)==0)
            return cur;
        cur=cur->next;
    }
    //Treating the last one separately because we didn't enter a loop for it because after it we already reach the end:
    if(strcmp(cur->ownerName,name)==0)
        return cur;
    //if If there is no one matching in the list, we will return NULL.
    return NULL;
}
void linkOwnerInCircularList(OwnerNode *newOwner) {
    //If the list is empty: we will initialize the head to be the received value and the head will point to itself:
    if(ownerHead == NULL) {
        ownerHead=newOwner;
        ownerHead->next=ownerHead;
        ownerHead->prev=ownerHead;
    }
    else {
        /*
         Rewire the top and bottom of the list.
         Connect the bottom to the new one and connect the top to the new one (each time from both directions).
        */
        newOwner->prev=ownerHead->prev;
        ownerHead->prev->next=newOwner;
        ownerHead->prev=newOwner;
        newOwner->next=ownerHead;
    }
}
void removeOwnerFromCircularList(OwnerNode *target) {
    if(target==ownerHead) {
        /*
         *First edge case: We need to delete the head of the list but it is not unique.
         *In this case, we move the pointer to the head of the list one step forward.
        */
        if(ownerHead!=ownerHead->next)
            ownerHead=ownerHead->next;
        /*
         *Second edge case: The head of the list is the only one.
         *In this case we simply release the head and change the global pointer to NULL
        */
        else {
            freeOwnerNode(target);
            ownerHead=NULL;
            return;
        }
    }
    /*
     *In any case (Except the head is the only one on the list):
     *you need to rewire so that the one before the deletion and the one after the deletion point to each other.
    */
    target->prev->next = target->next;
    target->next->prev = target->prev;
    //freeing the deleted Node:
    freeOwnerNode(target);
}
void swapOwnerData(OwnerNode *a, OwnerNode *b) {
    //Classic substitution of the name and root using a temporary variable:
    PokemonNode *tempRoot=a->pokedexRoot;
    char* tempName=a->ownerName;
    a->ownerName=b->ownerName;
    b->ownerName=tempName;
    a->pokedexRoot=b->pokedexRoot;
    b->pokedexRoot=tempRoot;
}

//functions for the binTree
PokemonNode *searchPokemonDFS(PokemonNode *root, int id) {
    //if the current root is empty:
    if(root==NULL)
        return NULL;
    //in case we found:
    if(root->data->id==id)
        return root;
    //checking left root:
    PokemonNode* left=searchPokemonDFS(root->left,id);
    if(left!=NULL)
        return left;
    //checking right root:
    PokemonNode* right=searchPokemonDFS(root->right,id);
    if(right!=NULL)
        return right;
    //if we haven't found anything:
    return NULL;
}
void insertPokemonNode(PokemonNode *root, PokemonNode *newNode,OwnerNode *owner) {
    //in case the first root is empty we need to change the main pointer in the owner
    if(owner->pokedexRoot==NULL) {
        owner->pokedexRoot=newNode;
        return;
    }
    //try going left:
    if(root->data->id>newNode->data->id) {
        //if there is place to insert:
        if(root->left==NULL)
            root->left=newNode;
        //else we are continue exploring this branch
        else
            insertPokemonNode(root->left,newNode,owner);
        return;
    }
    //same on right:
    if(root->data->id<newNode->data->id) {
        if(root->right==NULL)
            root->right=newNode;
        else
            insertPokemonNode(root->right, newNode,owner);
    }
    /*
     *We only reach this line if the ID already exists in the tree
     *and we will simply ignore this case in this operation.
    */
}
void displayAlphabetical(PokemonNode *root) {
    //allocating first place on the array
    NodeArray* pokemonArr=(NodeArray*)malloc(sizeof(NodeArray));
    if(!pokemonArr)
        exit(1);
    pokemonArr->size=0;
    //adding all nodes in the root to the array:
    collectAll(root,pokemonArr);
    //classic Bubble sort:
    int isSwaped=1;
    while(isSwaped==1) {
        isSwaped=0;
        for(int i=0;i<pokemonArr->size-1;i++) {
            if(strcmp(pokemonArr->nodes[i]->data->name,pokemonArr->nodes[i+1]->data->name)>0) {
                PokemonNode* temp=pokemonArr->nodes[i];
                pokemonArr->nodes[i]=pokemonArr->nodes[i+1];
                pokemonArr->nodes[i+1]=temp;
                isSwaped=1;
            }
        }
    }
    //printing sorted array:
    for(int i=0;i<pokemonArr->size;i++)
        printPokemonNode(pokemonArr->nodes[i]);
    //freeing all allocated data used in the array
    free(pokemonArr->nodes);
    free(pokemonArr);
}
void BFSGeneric(PokemonNode *root, VisitNodeFunc visit){
    //creating queue
    PokemonQueue *queue=createQueue();
    //classic BFS scan
    enQueue(root,queue);
    while (queue->front!=NULL) {
        PokemonNode *cur=deQueue(queue);
        //Apply the resulting function to each link in the scan.
        visit(cur);
        if(cur->left!=NULL)
            enQueue(cur->left,queue);
        if(cur->right!=NULL)
            enQueue(cur->right,queue);
    }
    //freeing the queue:
    free(queue);
}
void preOrderGeneric(PokemonNode *root, VisitNodeFunc visit) {
    //if we gut to the end of the current root:
    if(root==NULL)
        return;
    visit(root);
    preOrderGeneric(root->left, visit);
    preOrderGeneric(root->right, visit);
}
void inOrderGeneric(PokemonNode *root, VisitNodeFunc visit) {
    //if we gut to the end of the current root:
    if(root==NULL)
        return;
    inOrderGeneric(root->left, visit);
    visit(root);
    inOrderGeneric(root->right, visit);
}
void postOrderGeneric(PokemonNode *root, VisitNodeFunc visit) {
    //if we gut to the end of the current root:
    if(root==NULL)
        return;
    postOrderGeneric(root->left, visit);
    postOrderGeneric(root->right, visit);
    visit(root);
}
int removePokemonByID(OwnerNode* owner,PokemonNode *root, int id) {
    //in case of empty tree we will return false
    if(root==NULL)
        return 0;
    //if we are in the head
    //we can only successes this check on the first call because after this we are checking left and right:
    if(root->data->id==id) {
        //If the top of the tree needs to be deleted, then the owner's pointer needs to be updated.
        owner->pokedexRoot=removeNodeBST(root);
        return 1;
    }
    //if we need to delete left
    if(root->right!=NULL && root->right->data->id==id) {
        root->right=removeNodeBST(root->right);
        return 1;
    }
    //same for right
    if(root->left!=NULL && root->left->data->id==id) {
        root->left=removeNodeBST(root->left);
        return 1;
    }
    //continue searching:
    int deleteLeft=removePokemonByID(owner,root->left,id);
    if(deleteLeft)
        return 1;
    return removePokemonByID(owner,root->right,id);
}
PokemonNode *removeNodeBST(PokemonNode *root) {
    //in case of 0 children:
    if(root->left==NULL && root->right==NULL) {
        freePokemonNode(root);
        return NULL;
    }
    //one child:
    if(root->left==NULL && root->right!=NULL) {
        PokemonNode*temp=root->right;
        freePokemonNode(root);
        return temp;
    }
    if(root->left!=NULL && root->right==NULL) {
        PokemonNode*temp=root->left;
        freePokemonNode(root);
        return  temp;
    }
    //two children:
    //We will find the one that needs to replace root:
    PokemonNode *successor = root->right;
    PokemonNode *successorParent = root;
    while (successor->left != NULL) {
        successorParent = successor;
        successor = successor->left;
    }
    //Releasing root's information and then rebooting it to the alternate information:
    free(root->data->name);
    free(root->data);
    root->data = successor->data;
    //Now we want to delete the successor from the tree because we moved it instead of root:
    successor->data = NULL;
    //Treatment of cases where the mother is the right or left child of her parent:
    if (successorParent->left == successor)
        successorParent->left = removeNodeBST(successor);
    else
        successorParent->right = removeNodeBST(successor);
    return root;
}

//functions for Queues(for BFS):
PokemonQueue *createQueue() {
    //creating empty queue:
    PokemonQueue *queue=(PokemonQueue*)malloc(sizeof(PokemonQueue));
    if(!queue)
        exit(1);
    queue->front=NULL;
    queue->rear=NULL;
    return queue;
}
void enQueue(PokemonNode *binNode,PokemonQueue *queue) {
    //creating the new node:
    PokemonQueueNode *queueNode=(PokemonQueueNode*)malloc(sizeof(PokemonQueueNode));
    if(!queueNode)
        exit(1);
    queueNode->binNode=binNode;
    queueNode->next=NULL;
    //if list is empty:
    if(queue->rear==NULL) {
        queue->rear=queueNode;
        queue->front=queueNode;
        return;
    }
    //Wiring the new node to the end of the queue
    queue->rear->next=queueNode;
    queue->rear=queueNode;
}
PokemonNode *deQueue(PokemonQueue *queue) {
    //in case of empty queue:
    if(queue->front==NULL)
        return NULL;
    //getting the removed node
    PokemonQueueNode *removedNode=queue->front;
    //updating to the new front
    queue->front=queue->front->next;
    //Treatment in the case where the deleted node was the only node:
    if(queue->front==NULL)
        queue->rear=NULL;
    //Release the deleted queue node and return binary node
    PokemonNode* removedBin=removedNode->binNode;
    free(removedNode);
    return removedBin;
}

//functions for Node Array(for display alphabetical):
void collectAll(PokemonNode *root, NodeArray *na) {
    //in case we ended the adding:
    if(root==NULL)
        return;
    //adding the current node:
    addNode(na,root);
    //recursively adding the all the others:
    collectAll(root->left,na);
    collectAll(root->right,na);
}
void addNode(NodeArray *na, PokemonNode *node) {
    //in case the array is empty we are only need to malloc and not reallocate:
    if(na->size==0) {
        na->nodes=(PokemonNode**)malloc(sizeof(PokemonNode*));
        if(!na->nodes)
            exit(1);
        na->nodes[0]=node;
        na->size=1;
    }
    else {
        na->nodes=realloc(na->nodes,(na->size+1)*sizeof(PokemonNode*));
        if(!na->nodes)
            exit(1);
        na->nodes[na->size]=node;
        na->size++;
    }
}

//create functions:
OwnerNode *createOwner(char *ownerName, PokemonNode *starter) {
    //creating the owner:
    OwnerNode *newOwner=(OwnerNode *)malloc(sizeof(OwnerNode));
    if(!newOwner)
        exit(1);
    newOwner->ownerName=ownerName;
    newOwner->pokedexRoot=starter;
    //Print an appropriate message (this function is used only in one case where printing is needed)
    printf("New Pokedex created for %s with starter %s.\n",ownerName,starter->data->name);
    return newOwner;
}
PokemonNode* createPokemonNode(int id) {
    //creating block of data in the heap:
    PokemonData* newData=(PokemonData*)malloc(sizeof(PokemonData));
    if(!newData)
        exit(1);
    newData->id=id;
    //help index varible
    int arrIndex=id-1;
    //Taking all the information from the information system (copying the information where needed):
    newData->name=myStrdup(pokedex[arrIndex].name);
    newData->TYPE=pokedex[arrIndex].TYPE;
    newData->hp=pokedex[arrIndex].hp;
    newData->attack=pokedex[arrIndex].attack;
    newData->CAN_EVOLVE=pokedex[arrIndex].CAN_EVOLVE;
    //creating the node itself
    PokemonNode* newNode=(PokemonNode*)malloc(sizeof(PokemonNode));
    if(!newNode)
        exit(1);
    newNode->data=newData;
    newNode->left=NULL;
    newNode->right=NULL;

    return newNode;
}

//free functions:
void freePokemonNode(PokemonNode *node) {
    //This check needs to be done because there are cases (removNodeBST) where the information is NULL.
    if(node->data!=NULL) {
        free(node->data->name);
        free(node->data);
    }
    free(node);
}
void freeOwnerNode(OwnerNode *owner) {
    //freeing all allocated data:
    free(owner->ownerName);
    freePokemonTree(owner->pokedexRoot);
    free(owner);
}
void freePokemonTree(PokemonNode *root) {
    //recursively freeing the whole tree
    if(root==NULL)
        return;
    freePokemonTree(root->left);
    freePokemonTree(root->right);
    freePokemonNode(root);
}
void freeAllOwners() {
    //in case of empty list:
    if(ownerHead==NULL)
        return;
    //in case of only one Node
    if(ownerHead==ownerHead->next) {
        freeOwnerNode(ownerHead);
        return;
    }
    //Go through the entire list and release everything.
    OwnerNode *current=ownerHead->next,*temp=ownerHead->next;
    while(current!=ownerHead) {
        temp=current->next;
        freeOwnerNode(current);
        current=temp;
    }
    //Erasing the head at the end because they used it to know when to stop
    freeOwnerNode(ownerHead);
}

void mainMenu()
{
    int choice;
    do
    {
        printf("\n=== Main Menu ===\n");
        printf("1. New Pokedex\n");
        printf("2. Existing Pokedex\n");
        printf("3. Delete a Pokedex\n");
        printf("4. Merge Pokedexes\n");
        printf("5. Sort Owners by Name\n");
        printf("6. Print Owners in a direction X times\n");
        printf("7. Exit\n");
        choice = readIntSafe("Your choice: ");

        switch (choice)
        {
        case 1:
            openPokedexMenu();
            break;
        case 2:
            enterExistingPokedexMenu();
            break;
        case 3:
            deletePokedex();
            break;
        case 4:
            mergePokedexMenu();
            break;
        case 5:
            sortOwners();
            break;
        case 6:
            printOwnersCircular();
            break;
        case 7:
            printf("Goodbye!\n");
            break;
        default:
            printf("Invalid.\n");
        }
    } while (choice != 7);
}
void openPokedexMenu() {
    //getting the name
    printf("Your name: ");
    char *ownerName=getDynamicInput();
    //checking if owner with this name is already existed:
    if(findOwnerByName(ownerName)!=NULL) {
        printf("Owner '%s' already exists. Not creating a new Pokedex.\n",ownerName);
        //getDynamicInput Always allocates:
        free(ownerName);
        return;
    }
    //getting the first Pokémon:
    int starterChoice=readIntSafe("Choose Starter:\n1. Bulbasaur\n2. Charmander\n3. Squirtle\nYour choice: ");
    int starterPokemonId;
    switch (starterChoice) {
        case 1:
            starterPokemonId=BULBASAUR_ID;
            break;
        case 2:
            starterPokemonId=CHARMANDER_ID;
            break;
        case 3:
            starterPokemonId=SQUIRTLE_ID;
            break;
        default:
            printf("Invalid Choice.\n");
            free(ownerName);
        return;
    }
    //creating first Pokémon:
    PokemonNode* starterPokemon=createPokemonNode(starterPokemonId);
    //creating the owner and linking it into the list
    OwnerNode* newOwner=createOwner(ownerName,starterPokemon);
    linkOwnerInCircularList(newOwner);
}

void enterExistingPokedexMenu(){
    if(ownerHead==NULL) {
        printf("No existing Pokedexes.");
        return;
    }
    printf("\nExisting Pokedexes:\n");
    //printing all options:
    printf("1. %s\n",ownerHead->ownerName);
    OwnerNode *itreator = ownerHead->next;
    //loop stops when we came back to the head
    for(int i=2;itreator!=ownerHead;i++) {
        printf("%d. %s\n",i,itreator->ownerName);
        itreator = itreator->next;
    }
    int choice = readIntSafe("Choose a Pokedex by number: ");
    //getting the needed owner according to users choice
    OwnerNode* cur=ownerHead;
    for (int i=2;i<=choice; i++)
        cur = cur->next;

    printf("\nEntering %s's Pokedex...\n", cur->ownerName);

    int subChoice;
    do
    {
        printf("\n-- %s's Pokedex Menu --\n", cur->ownerName);
        printf("1. Add Pokemon\n");
        printf("2. Display Pokedex\n");
        printf("3. Release Pokemon (by ID)\n");
        printf("4. Pokemon Fight!\n");
        printf("5. Evolve Pokemon\n");
        printf("6. Back to Main\n");

        subChoice = readIntSafe("Your choice: ");

        switch (subChoice)
        {
            case 1:
                addPokemon(cur);
            break;
            case 2:
                displayMenu(cur);
            break;
            case 3:
                freePokemon(cur);
            break;
            case 4:
                pokemonFight(cur);
            break;
            case 5:
                evolvePokemon(cur);
            break;
            case 6:
                printf("Back to Main Menu.\n");
            break;
            default:
                printf("Invalid choice.\n");
        }
    } while (subChoice != 6);
}
void addPokemon(OwnerNode* owner) {
        int id=readIntSafe("Enter ID to add: ");
        //checking is this is a vaild id:
        if(id<1 || id>POKEMONS_AMOUNT) {
            printf("Invalid ID.");
            return;
        }
        //in case pokemon already exsist
        if(searchPokemonDFS(owner->pokedexRoot,id)!=NULL)
            printf("Pokemon with ID %d is already in the Pokedex. No changes made.\n",id);
        else {
            //creating new node and inserting it into the tree
            insertPokemonNode(owner->pokedexRoot,createPokemonNode(id),owner);
            printf("Pokemon %s (ID %d) added.\n",pokedex[id-1].name,id);
        }
}
void displayMenu(OwnerNode *owner)
{
    if (!owner->pokedexRoot)
    {
        printf("Pokedex is empty.\n");
        return;
    }

    printf("Display:\n");
    printf("1. BFS (Level-Order)\n");
    printf("2. Pre-Order\n");
    printf("3. In-Order\n");
    printf("4. Post-Order\n");
    printf("5. Alphabetical (by name)\n");

    int choice = readIntSafe("Your choice: ");

    switch (choice)
    {
        case 1:
            BFSGeneric(owner->pokedexRoot,printPokemonNode);
        break;
        case 2:
            preOrderGeneric(owner->pokedexRoot,printPokemonNode);
        break;
        case 3:
            inOrderGeneric(owner->pokedexRoot,printPokemonNode);
        break;
        case 4:
            postOrderGeneric(owner->pokedexRoot,printPokemonNode);
        break;
        case 5:
            displayAlphabetical(owner->pokedexRoot);
        break;
        default:
            printf("Invalid choice.\n");
    }
}
void freePokemon(OwnerNode *owner) {
    if(owner->pokedexRoot==NULL) {
        printf("No Pokemon to release.\n");
        return;
    }
    int id=readIntSafe("Enter Pokemon ID to release: ");
    //in case we didnt find the pokemon the function will return null
    if(removePokemonByID(owner,owner->pokedexRoot,id)==0)
        printf("No Pokemon with ID %d found.\n",id);
    else
        printf("Removing Pokemon %s (ID %d).\n",pokedex[id-1].name,id);
}
void pokemonFight(OwnerNode *owner) {
    if(owner->pokedexRoot==NULL) {
        printf("Pokedex is empty.\n");
        return;
    }
    //getting input
    PokemonNode* firstPokemon=searchPokemonDFS(owner->pokedexRoot,
        readIntSafe("Enter ID of the first Pokemon: "));
    PokemonNode* secondPokemon=searchPokemonDFS(owner->pokedexRoot,
        readIntSafe("Enter ID of the second Pokemon: "));
    if(firstPokemon==NULL || secondPokemon==NULL) {
        printf("One or both Pokemon IDs not found.\n");
        return;
    }
    //computing score:
    double firstScore = (double)(firstPokemon->data->attack)*ATTACK_SCORE_FACTOR+
        (double)(firstPokemon->data->hp)*HP_SCORE_FACTOR;
    double secondScore= (double)(secondPokemon->data->attack)*ATTACK_SCORE_FACTOR+
        (double)(secondPokemon->data->hp)*HP_SCORE_FACTOR;
    //printing result:
    printf("Pokemon 1: %s (Score = %.2f)\nPokemon 2: %s (Score = %.2f)\n",
        firstPokemon->data->name,firstScore,secondPokemon->data->name,secondScore);
    if(firstScore-secondScore>0)
        printf("%s wins!\n",firstPokemon->data->name);
    else if(firstScore-secondScore<0)
        printf("%s wins!\n",secondPokemon->data->name);
    else
        printf("It's a tie!\n");
}
void evolvePokemon(OwnerNode *owner) {
    //in case pokedex empty
    if(owner->pokedexRoot==NULL) {
        printf("Cannot evolve. Pokedex empty.\n");
        return;
    }
    int oldID=readIntSafe("Enter ID of Pokemon to evolve: ");
    PokemonNode* current=searchPokemonDFS(owner->pokedexRoot,oldID);
    //in case the poke choosen isnt in the pokedex
    if(current==NULL) {
        printf("No Pokemon with ID %d found.\n", oldID);
        return;
    }
    //in case the poke choosen cant evlove
    if(current->data->CAN_EVOLVE==CANNOT_EVOLVE) {
        printf("%s (ID %d) cannot evolve.\n",current->data->name,oldID);
        return;
    }
    int newID=oldID+1;
    //in case the evolved pokemon already exist we will delete the old one
    if(searchPokemonDFS(owner->pokedexRoot,newID)!=NULL) {
        printf("Evolution ID %d (%s) already in the Pokedex. Releasing %s (ID %d).\nRemoving Pokemon %s (ID %d).\n",
            newID,pokedex[newID-1].name,pokedex[oldID-1].name,oldID,pokedex[oldID-1].name,oldID);
        removePokemonByID(owner,owner->pokedexRoot,oldID);
        return;
    }
    //deleting the old own and inserting the new one:
    removePokemonByID(owner,owner->pokedexRoot,oldID);
    insertPokemonNode(owner->pokedexRoot,createPokemonNode(newID),owner);
    printf("Removing Pokemon %s (ID %d).\nPokemon evolved from %s (ID %d) to %s (ID %d).\n",
        pokedex[oldID-1].name,oldID,pokedex[oldID-1].name,oldID,pokedex[newID-1].name,newID);
}

void deletePokedex() {
    if(ownerHead==NULL) {
        printf("No existing Pokedexes to delete.\n");
        return;
    }
    printf("\n=== Delete a Pokedex ===\n");
    //printing options:
    printf("1. %s\n",ownerHead->ownerName);
    OwnerNode *ownerHelper = ownerHead->next;
    for(int i=2;ownerHelper!=ownerHead;i++) {
        printf("%d. %s\n",i,ownerHelper->ownerName);
        ownerHelper = ownerHelper->next;
    }
    //getting user's choice:
    int choice = readIntSafe("Choose a Pokedex to delete by number: ");
    OwnerNode* ownerChoosed=ownerHead;
    for (int i=2;i<=choice; i++)
        ownerChoosed = ownerChoosed->next;
    printf("Deleting %s's entire Pokedex...\n",ownerChoosed->ownerName);
    removeOwnerFromCircularList(ownerChoosed);
    printf("Pokedex deleted.\n");
}
void mergePokedexMenu(void) {
    if(ownerHead==NULL || ownerHead==ownerHead->next) {
        printf("Not enough owners to merge.\n");
        return;
    }
    printf("\n=== Merge Pokedexes ===\nEnter name of first owner: ");
    char *firstOwnerName=getDynamicInput();
    OwnerNode *firstOwner=findOwnerByName(firstOwnerName);
    if(firstOwner==NULL) {
        printf("One or both owners not found.\n");
        return;
    }
    printf("Enter name of second owner: ");
    char *secondOwnerName=getDynamicInput();
    OwnerNode *secondOwner=findOwnerByName(secondOwnerName);
    if(secondOwner==NULL) {
        printf("One or both owners not found.\n");
        return;
    }
    //freeing allocated memory:
    free(firstOwnerName);
    free(secondOwnerName);

    printf("Merging %s and %s...\nMerge completed.\nOwner '%s' has been removed after merging.\n"
        ,firstOwner->ownerName,secondOwner->ownerName,secondOwner->ownerName);
    //Classic BFS search on the second Pokedex:
    PokemonQueue *queue=createQueue();
    enQueue(secondOwner->pokedexRoot,queue);
    while (queue->front!=NULL) {
        PokemonNode *cur=deQueue(queue);
        /*
         *For each node that is passed, we check if it already exists in the first tree.
         *If it does not, we copy the current link and insert it into the second tree.
         *
        */
        if(searchPokemonDFS(firstOwner->pokedexRoot,cur->data->id)==NULL)
            insertPokemonNode(firstOwner->pokedexRoot,createPokemonNode(cur->data->id),firstOwner);
        if(cur->left!=NULL)
            enQueue(cur->left,queue);
        if(cur->right!=NULL)
            enQueue(cur->right,queue);
    }
    free(queue);
    //removing the second owner:
    removeOwnerFromCircularList(secondOwner);
}
void sortOwners() {
    if(ownerHead==NULL || ownerHead->next==ownerHead) {
        printf("0 or 1 owners only => no need to sort.\n");
        return;
    }
    //classic bubble sort:
    OwnerNode *iterator;
    int isSwaped=1;
    while(isSwaped==1) {
        isSwaped=0;
        iterator=ownerHead;
        while(iterator->next!=ownerHead) {
            if(strcmp(iterator->ownerName,iterator->next->ownerName)>0) {
                isSwaped=1;
                swapOwnerData(iterator,iterator->next);
            }
            iterator=iterator->next;
        }
    }
    printf("Owners sorted by name.\n");
}

void printOwnersCircular() {
    if(ownerHead==NULL) {
        printf("No owners.\n");
        return;
    }
    printf("Enter direction (F or B): ");
    char* direction=getDynamicInput();
    //getting right input:
    while(strcmp(direction,"F")!=0 && strcmp(direction,"B")!=0 &&
        strcmp(direction,"f")!=0 && strcmp(direction,"b")!=0) {
        free(direction);
        printf("Invalid direction, must be L or R.\n");
        printf("Enter direction (F or B):");
        direction=getDynamicInput();
    }
    int printsAmount = readIntSafe("How many prints? ");
    OwnerNode *iterator=ownerHead;
    //Move in a circular motion as much as required.
    for(int i=1;i<=printsAmount;i++) {
        printf("[%d] %s\n",i,iterator->ownerName);
        if(strcmp(direction,"F")==0 || strcmp(direction,"f")==0)
            iterator=iterator->next;
        else
            iterator=iterator->prev;
    }
    free(direction);
}

int main(){
    mainMenu();
    freeAllOwners();
    return 0;
}