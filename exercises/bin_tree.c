#include <stdio.h>
#include <stdlib.h>

typedef struct  s_student
{
    char * name;
    int note;
} t_student;

// void min_to_root()
// {

// }

void swap(t_student *child, t_student *parent)
{
    t_student tmp;

    tmp = *child;
    *child = *parent;
    *parent = tmp;
}



void min_to_root(t_student **tree, int len)
{
    t_student   *child;
    t_student   *parent;
    int         parent_idx;
    int         child_idx;

    child_idx = len - 1;
    printf("---------------------c|%d\n", child_idx);
    if (child_idx == 0)
        return;
    child = tree[child_idx];
    parent_idx = (child_idx - 1) / 2;
    printf("---------------------p|%d\n", parent_idx);
    parent = tree[parent_idx];
    while(len)
    {
        printf("==================\n");
        if (child->note < parent->note)
        {
            swap(child, parent);
            child_idx = parent_idx;
            if (child_idx == 0)
                break;
            child = tree[child_idx];
            parent_idx = (child_idx - 1) / 2;
            parent = tree[parent_idx];
            printf("---------------------cc|%d\n", child_idx);
            printf("---------------------cp|%d\n", parent_idx);
        }
        len--;
    }
}

void max_to_root(t_student **tree, int len)
{
    t_student       *parent;
    t_student       *child;
    int             child_idx;
    int             parent_idx;

    child_idx = (len - 1);
    if (child_idx == 0)
        return;
    parent_idx = (child_idx - 1) / 2;
    child = tree[child_idx];
    parent = tree[parent_idx];
    while(len)
    {
        if (child->note > parent->note)
        {
            swap(child, parent);
            child_idx = parent_idx;
            if (child_idx == 0)
                break;
            parent_idx = (child_idx - 1) / 2;
            child = tree[child_idx];
            parent = tree[parent_idx];
        }
        len--;
    }
}

void    append_mode(t_student **tree, t_student *new, int mode)
{
    t_student   **first;
    int         len;

    len = 1;
    first = tree;
    while(*first)
    {
        first++;
        len++;
    }
    *first = new;
    first++;
    *first = NULL;
    first--;
    if (mode)
        min_to_root(tree, len);
    else
        max_to_root(tree, len);

}


void init_students(t_student *student, char *name, int note)
{
    student->name = name;
    student->note = note;
}

int main()
{
    t_student   **bin_tree;
    t_student   student1;
    t_student   student2;
    t_student   student3;
    t_student   student4;
    t_student   student5;
    t_student   student6;
    t_student   student7;
    t_student   student8;
    t_student   student9;

    bin_tree = malloc(sizeof(t_student *) * 100);
    *bin_tree = NULL;
    init_students(&student1,"ss_1", 90);
    init_students(&student2,"ss_2", 80);
    init_students(&student3,"ss_3", 100);
    init_students(&student4,"ss_4", 30);
    init_students(&student5,"ss_5", 20);
    init_students(&student6,"ss_6", 60);
    init_students(&student7,"ss_7", 95);
    init_students(&student8,"ss_8", 45);
    init_students(&student9,"ss_9", 5);

    append_mode(bin_tree, &student1, 1);
    append_mode(bin_tree, &student2, 1);
    append_mode(bin_tree, &student3, 1);
    append_mode(bin_tree, &student4, 1);
    append_mode(bin_tree, &student5, 1);
    append_mode(bin_tree, &student6, 1);
    append_mode(bin_tree, &student9, 1);
 
    printf("////////////////\n");
    while(*bin_tree)
    {
        printf("name:%s\nnote:%d\n", (*bin_tree)->name, (*bin_tree)->note);
        bin_tree++;
    }
}
  