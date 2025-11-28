#include<stdio.h>
#include<stdlib.h>
struct Node{
    struct Node *left;
    int data;
    struct Node *right;
};
struct Node *create_node(struct Node *left, int data, struct Node *right){
    struct Node *node=(struct Node*)malloc(sizeof(struct Node));
    if(node==NULL){
        printf("NO MEMORY IS CREATED YET\n");
        exit(0);
    }
    node->left=left;
    node->data=data;
    node->right=right;
    return node;
}
void insert(struct Node *root, struct Node *child){
    struct Node *current_node=root;
    struct Node *parent_node=NULL;
    while (current_node!=NULL)
    {
        parent_node=current_node;
        if(current_node->data<child->data){
            current_node=current_node->right;
        }else if(current_node->data>child->data){
            current_node=current_node->left;
        }
    }
    if(parent_node->data<child->data){
        parent_node->right=child;
    }else if(parent_node->data>child->data){
        parent_node->left=child;
    }else{
        return; //TO PREVENT THE DUPLICATE 
    }
}
struct Node *create_tree(){
    struct Node *root=create_node(NULL,10,NULL);
    int array[]={5,17,3,7,12,19,1,4};
    int size=8;
    for (int i = 0; i <size ; i++)
    {
        struct Node *child=create_node(NULL,array[i],NULL);
        insert(root,child);
    }
    return root;
}
//EXPLORE THE PRE-ORDER-TRAVERSING 
void preOrderTraversing(struct Node *root){
    if(root==NULL){
        return;
    }
    printf("NODE:%d\t",root->data);
    preOrderTraversing(root->left);
    preOrderTraversing(root->right);
}
//EXPLORE THE POST-ORDER-TRAVERSING 
void postOrderTraversing(struct Node *root){
    if(root==NULL){
        return;
    }
    postOrderTraversing(root->left);
    postOrderTraversing(root->right);
    printf("NODE:%d\t",root->data);
}
//EXPLORE THE IN-ORDER-TRAVERSING 
void inOrderTraversing(struct Node *root){
    if(root==NULL){
        return;
    }
    inOrderTraversing(root->left);
    printf("NODE:%d\t",root->data);
    inOrderTraversing(root->right);
}
//EXPLORE THE MINIMUM NODE 
struct Node *minimum(struct Node *root){
    struct Node *target_node=root;
    while (target_node->left!=NULL)
    {
        target_node=target_node->left;
    }
    return target_node;
}
//FREE THE MEMORY 
void free_memory(struct Node *root){
    if(root==NULL){
        return;
    }
    free_memory(root->left);
    free_memory(root->right);
    free(root);
}
int main(){
    struct Node *root=create_tree();
    //AFTER PRE-ORDER-TRAVERSING 
    preOrderTraversing(root);
    printf("\n");
    //AFTER POST-ORDER-TRAVERSING 
    postOrderTraversing(root);
    printf("\n");
    //AFTER IN-ORDER-TRAVERSING 
    inOrderTraversing(root);
    printf("\n");
    //GET THE MINIMUM NODE OF THE TREE
    printf("THE MINIMUM NODE OF THE TREE IS:=>%d\n",minimum(root)->data);
    free_memory(root);
    return 0;
}