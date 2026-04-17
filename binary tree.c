#include <stdio.h>
 #include <stdlib.h>
 // 二叉链表节点结构
 typedef struct Node {
     int data;               // 存储字符：运算符、数字、或空格
     struct Node *lchild, *rchild;
 } BiTNode, *BiTree;
 int N;  // 表达式长度（保持教材全局写法）
 // 根据顺序数组递归创建二叉树（教材原版逻辑）
 BiTree CreateBiTree(int *nodelist, int position) {
     if (position > N || nodelist[position] == ' ') {
         return NULL;
     }
     BiTree p = (BiTree)malloc(sizeof(BiTNode));
     if (!p) {
         printf("内存分配失败！\n");
         exit(1);
     }
     p->data = nodelist[position];
     p->lchild = CreateBiTree(nodelist, 2 * position);
     p->rchild = CreateBiTree(nodelist, 2 * position + 1);
     return p;
 }
 // 运算符计算（教材原版）
 int Get_Value(int oper, int op1, int op2) {
     switch ((char)oper) {
         case '*': return op1 * op2;
         case '/': return op1 / op2;
         case '+': return op1 + op2;
         case '-': return op1 - op2;
         default: return 0;
     }
 }
 // 递归计算表达式值（教材原版）
 int Calculate(BiTree T) {
     if (!T) return 0;
     // 叶子节点：数字
     if (!T->lchild && !T->rchild) {
         return T->data - '0';  // 字符转整数
     }
     int op1 = Calculate(T->lchild);
     int op2 = Calculate(T->rchild);
     return Get_Value(T->data, op1, op2);
 }
 // -------- 新增：三种遍历函数（教材没有但作业常用） --------
 void PreOrder(BiTree T) {
     if (!T) return;
     printf("%c ", (char)T->data);
     PreOrder(T->lchild);
     PreOrder(T->rchild);
 }
 void InOrder(BiTree T) {
     if (!T) return;
     InOrder(T->lchild);
     printf("%c ", (char)T->data);
     InOrder(T->rchild);
 }
 void PostOrder(BiTree T) {
     if (!T) return;
     PostOrder(T->lchild);
     PostOrder(T->rchild);
     printf("%c ", (char)T->data);
 }
 // -------- 新增：释放二叉树内存 --------
 void FreeTree(BiTree T) {
     if (!T) return;
     FreeTree(T->lchild);
     FreeTree(T->rchild);
     free(T);
 }
 int main() {
     // 教材原版顺序数组
     int nodelist[8] = {' ', '*', '+', '-', '1', '2', '6', '3'};
     N = 7;  // 表达式长度
     BiTree T = CreateBiTree(nodelist, 1);
     // 打印三种遍历（教材没有，我加上的）
     printf("先序遍历："); PreOrder(T); printf("\n");
     printf("中序遍历："); InOrder(T);  printf("\n");
     printf("后序遍历："); PostOrder(T); printf("\n\n");
     // 计算并输出结果（与教材完全一致）
     int cal_result = Calculate(T);
     printf("Calculate result is [ %d ]\n", cal_result);
     // 释放内存，规范写法
     FreeTree(T);
     return 0;
 }