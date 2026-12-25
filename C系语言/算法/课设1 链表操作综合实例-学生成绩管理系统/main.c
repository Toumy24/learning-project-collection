#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define F(i,l,r) for(int i=l;i<=r;++i)
#define D(i,r,l) for(int i=r;i>=l;--i)
#define Fs(i,l,r,c) for(int i=l;i<=r;c)
#define Ds(i,r,l,c) for(int i=r;i>=l;c)
#define MEM(x,a) memset(x,a,sizeof(x))
#define FK(x) MEM(x,0)
#define p_b push_back
#define sz(a) ((int)a.size())
#define iter(a,p) (a.begin()+p)

namespace Flandre_Scarlet
{
    struct Student
    {
        char id[15];            //学号
        char name[20];          //姓名
        double score;           //成绩
    };
    typedef struct LNode
    {
        Student data;
        struct LNode *next;
    } LNode, *LinkList;

    LinkList L = NULL;
    int choice;

    void InitList_L(LinkList *L)            //初始化单链表
    {
        *L = (LNode *)malloc(sizeof(LNode));
        if (*L == NULL) { printf("内存分配失败！\n"); exit(1); }
        (*L)->next = NULL;
    }

    void ClearList(LinkList L)
    {
        LNode *p = L->next;
        while (p)
        {
            LNode *q = p->next;
            free(p);
            p = q;
        }
        L->next = NULL;
    }

    void DestroyList(LinkList *L)
    {
        if (*L == NULL) return;
        ClearList(*L);
        free(*L);
        *L = NULL;
    }

    int CreateList(LinkList L, const char *filename)   //从文件导入，跳过表头
    {
        FILE *fp = fopen(filename, "r");
        char line[256];
        Student s;
        LNode *tail;
        int count = 0;

        if (fp == NULL) return -1;
        ClearList(L);
        if (fgets(line, sizeof(line), fp) == NULL) { fclose(fp); return 0; }

        tail = L;
        while (fscanf(fp, "%14s %19s %lf", s.id, s.name, &s.score) == 3)
        {
            LNode *node = (LNode *)malloc(sizeof(LNode));
            if (node == NULL) break;
            node->data = s;
            node->next = NULL;
            tail->next = node;
            tail = node;
            count++;
        }
        fclose(fp);
        return count;
    }

    int ListInsert(LinkList L, int i, Student e)       //第i个位置插入
    {
        LNode *p, *node;
        int j = 0;

        if (i < 1) return 0;
        for (p = L->next; p; p = p->next)
            if (strcmp(p->data.id, e.id) == 0) return -2;

        p = L;
        while (p && j < i - 1) { p = p->next; j++; }
        if (p == NULL) return 0;

        node = (LNode *)malloc(sizeof(LNode));
        if (node == NULL) return 0;
        node->data = e;
        node->next = p->next;
        p->next = node;
        return 1;
    }

    int Search(LinkList L, int mode, const char *key)  //mode=1按学号，2按姓名
    {
        LNode *p;
        int count = 0;
        for (p = L->next; p; p = p->next)
        {
            int match = (mode == 1) ? (strcmp(p->data.id, key) == 0)
                                    : (strcmp(p->data.name, key) == 0);
            if (match)
            {
                if (count == 0) printf("查找成功！\n");
                printf("该学生成绩为：%s, %s, %.1f\n",
                       p->data.id, p->data.name, p->data.score);
                count++;
            }
        }
        if (count == 0) printf("查找失败！\n");
        return count;
    }

    int Delete(LinkList L, const char *id, const char *name)   //学号姓名匹配则删
    {
        LNode *prev = L, *p = L->next;
        while (p)
        {
            if (strcmp(p->data.id, id) == 0 &&
                strcmp(p->data.name, name) == 0)
            {
                prev->next = p->next;
                free(p);
                return 1;
            }
            prev = p;
            p = p->next;
        }
        return 0;
    }

    int Modify(LinkList L, const char *id, const char *name, double newScore)
    {
        LNode *p;
        for (p = L->next; p; p = p->next)
        {
            if (strcmp(p->data.id, id) == 0 &&
                strcmp(p->data.name, name) == 0)
            {
                p->data.score = newScore;
                return 1;
            }
        }
        return 0;
    }

    void sortList(LinkList L)          //直接插入排序，成绩降序，只改指针
    {
        LNode *p, *q, *prev;
        if (L == NULL || L->next == NULL || L->next->next == NULL) return;

        p = L->next;
        L->next = NULL;
        while (p)
        {
            q = p->next;
            prev = L;
            while (prev->next && prev->next->data.score >= p->data.score)
                prev = prev->next;
            p->next = prev->next;
            prev->next = p;
            p = q;
        }
    }

    void Show(LinkList L)
    {
        LNode *p = L->next;
        int i = 1;
        printf("当前学生成绩管理系统信息（链表）读出：\n");
        if (p == NULL) { printf("链表为空！\n"); return; }
        printf("序号\t学号\t\t姓名\t\t成绩\n");
        for (; p; p = p->next, i++)
            printf("%d\t%s\t\t%s\t\t%.1f\n",
                   i, p->data.id, p->data.name, p->data.score);
    }

    int Save(LinkList L, const char *filename)
    {
        FILE *fp = fopen(filename, "w");
        LNode *p;
        if (fp == NULL) return 0;
        fprintf(fp, "学号\t姓名\t成绩\n");
        for (p = L->next; p; p = p->next)
            fprintf(fp, "%s\t%s\t%.1f\n",
                    p->data.id, p->data.name, p->data.score);
        fclose(fp);
        return 1;
    }

    void ShowMenu()
    {
        printf("\n==================================================\n");
        printf("              欢迎使用学生成绩管理系统\n");
        printf("==================================================\n");
        printf("  请按1：导入学生成绩！\n");
        printf("  请按2：查询学生成绩！\n");
        printf("  请按3：新增学生成绩！\n");
        printf("  请按4：删除学生成绩！\n");
        printf("  请按5：修改学生成绩！\n");
        printf("  请按6：学生成绩排序！\n");
        printf("  请按7：显示学生成绩！\n");
        printf("  请按8：导出学生成绩！\n");
        printf("  请按0：退出系统！\n");
        printf("==================================================\n");
    }

    void ClearInput()
    {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) ;
    }

    void Input()    //交互式程序，输入分散在 Soviet 的菜单循环中
    {
    }

    void Soviet()   //主求解函数
    {
        InitList_L(&L);

        while (1)
        {
            ShowMenu();
            printf("请选择：");
            if (scanf("%d", &choice) != 1)
            {
                printf("输入无效，请输入数字！\n");
                ClearInput();
                continue;
            }

            switch (choice)
            {
            case 1:
            {
                int n = CreateList(L, "scores.txt");
                if (n < 0) printf("打开文件 scores.txt 失败！\n");
                else printf("从scores.txt导入学生成绩信息完毕！共 %d 条。\n", n);
                break;
            }
            case 2:
            {
                int mode;
                char key[20];
                printf("查询方式（1-按学号，2-按姓名）：");
                if (scanf("%d", &mode) != 1 || (mode != 1 && mode != 2))
                {
                    printf("查询方式有误！\n");
                    ClearInput();
                    break;
                }
                printf(mode == 1 ? "请输入所要查找的学生学号："
                                 : "请输入所要查找的学生姓名：");
                scanf("%19s", key);
                Search(L, mode, key);
                break;
            }
            case 3:
            {
                Student s;
                int pos, r;
                printf("请输入新增学生的信息，包括：学号 姓名 成绩（用空格隔开）：");
                if (scanf("%14s %19s %lf", s.id, s.name, &s.score) != 3)
                {
                    printf("输入格式有误！\n");
                    ClearInput();
                    break;
                }
                if (s.score < 0 || s.score > 100)
                {
                    printf("成绩应在0~100之间！\n");
                    break;
                }
                printf("请输入待插入的位置：");
                if (scanf("%d", &pos) != 1)
                {
                    printf("位置有误！\n");
                    ClearInput();
                    break;
                }
                r = ListInsert(L, pos, s);
                if (r == 1) printf("插入成功.\n");
                else if (r == -2) printf("该学号已存在，插入失败！\n");
                else printf("插入位置不合法，插入失败！\n");
                break;
            }
            case 4:
            {
                char id[15], name[20];
                printf("请输入所要删除的学生学号：");
                scanf("%14s", id);
                printf("请输入所要删除的学生姓名：");
                scanf("%19s", name);
                if (Delete(L, id, name))
                    printf("该学生成绩信息删除成功！\n");
                else
                    printf("学号和姓名不匹配！删除失败！\n");
                break;
            }
            case 5:
            {
                char id[15], name[20];
                double newScore;
                printf("请输入所要修改的学生学号：");
                scanf("%14s", id);
                printf("请输入所要修改的学生姓名：");
                scanf("%19s", name);
                printf("请输入想修改的新成绩：");
                if (scanf("%lf", &newScore) != 1)
                {
                    printf("成绩输入有误！\n");
                    ClearInput();
                    break;
                }
                if (newScore < 0 || newScore > 100)
                {
                    printf("成绩应在0~100之间！\n");
                    break;
                }
                if (Modify(L, id, name, newScore))
                    printf("该学生成绩信息修改成功！\n");
                else
                    printf("学号和姓名不匹配！修改失败！\n");
                break;
            }
            case 6:
                sortList(L);
                printf("按成绩从高到低进行排序！\n排序完毕！\n");
                break;
            case 7:
                Show(L);
                break;
            case 8:
                printf("当前学生成绩信息导出到外部文件...\n");
                if (Save(L, "NewScores.txt"))
                    printf("成绩信息导出到NewScores.txt完毕！\n");
                else
                    printf("导出失败！\n");
                break;
            case 0:
                DestroyList(&L);
                printf("感谢使用，再见！\n");
                return;
            default:
                printf("输入有误，请重新选择！\n");
                break;
            }
            printf("\n");
        }
    }

    #define Flan void
    Flan IsMyWife()    //主函数
    {
        Input();
        Soviet();
    }
}

int main()    //假的主函数
{
#ifdef _WIN32
    system("chcp 65001 > nul");
#endif
    Flandre_Scarlet::IsMyWife();
    getchar(); getchar();
    return 0;
}