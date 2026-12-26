#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 学生结构体
typedef struct Student {
    char id[20];        // 学号
    char name[30];      // 姓名
    float attend;       // 出勤(10%)
    float homework;     // 日常作业(5%)
    float groupWork;    // 小组作业(10%)
    float mid;          // 期中(25%)
    float final;        // 期末(50%)
    float total;        // 总评成绩
    struct Student* next;
} Stu;

Stu* head = NULL;

// 计算总评
void calcTotal(Stu* s) {
    s->total = s->attend * 0.10 + s->homework * 0.05
        + s->groupWork * 0.10 + s->mid * 0.25
        + s->final * 0.50;
}

// 创建新节点
Stu* createStu(char* id, char* name, float a, float h, float g, float m, float f) {
    Stu* p = (Stu*)malloc(sizeof(Stu));
    strcpy(p->id, id);
    strcpy(p->name, name);
    p->attend = a;
    p->homework = h;
    p->groupWork = g;
    p->mid = m;
    p->final = f;
    calcTotal(p);
    p->next = NULL;
    return p;
}

// 添加学生（尾插）
void addStu(Stu* newStu) {
    if (head == NULL) {
        head = newStu;
        return;
    }
    Stu* p = head;
    while (p->next != NULL) p = p->next;
    p->next = newStu;
}

// 按学号查询
Stu* searchById(char* id) {
    Stu* p = head;
    while (p != NULL) {
        if (strcmp(p->id, id) == 0)
            return p;
        p = p->next;
    }
    return NULL;
}

// 修改学生信息
int modifyStu(char* id) {
    Stu* s = searchById(id);
    if (s == NULL) return 0;
    printf("输入新的 出勤 作业 小组作业 期中 期末：");
    scanf("%f%f%f%f%f", &s->attend, &s->homework, &s->groupWork, &s->mid, &s->final);
    calcTotal(s);
    return 1;
}

// 删除学生
int delStu(char* id) {
    if (head == NULL) return 0;
    Stu* p = head, * pre = NULL;
    while (p != NULL && strcmp(p->id, id) != 0) {
        pre = p;
        p = p->next;
    }
    if (p == NULL) return 0;
    if (pre == NULL)
        head = p->next;
    else
        pre->next = p->next;
    free(p);
    return 1;
}

// 输出单个学生
void printStu(Stu* s) {
    printf("学号:%s 姓名:%s | 出勤:%.2f 作业:%.2f 小组作业:%.2f | 期中:%.2f 期末:%.2f | 总评:%.2f\n",
        s->id, s->name, s->attend, s->homework, s->groupWork, s->mid, s->final, s->total);
}

// 遍历打印全部
void printAll() {
    Stu* p = head;
    if (p == NULL) {
        printf("暂无学生信息！\n");
        return;
    }
    while (p != NULL) {
        printStu(p);
        p = p->next;
    }
}

// 保存到文件
void saveToFile(const char* filename) {
    FILE* fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("文件打开失败！\n");
        return;
    }
    Stu* p = head;
    while (p != NULL) {
        fprintf(fp, "%s %s %.2f %.2f %.2f %.2f %.2f\n",
            p->id, p->name, p->attend, p->homework, p->groupWork, p->mid, p->final);
        p = p->next;
    }
    fclose(fp);
    printf("数据保存成功！\n");
}

// 从文件加载
void loadFromFile(const char* filename) {
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("文件不存在，无初始数据！\n");
        return;
    }
    char id[20], name[30];
    float a, h, g, m, f;
    while (fscanf(fp, "%s %s %f %f %f %f %f", id, name, &a, &h, &g, &m, &f) == 7) {
        addStu(createStu(id, name, a, h, g, m, f));
    }
    fclose(fp);
    printf("数据加载成功！\n");
}

// 按总评降序排序（冒泡，链表）
void sortByTotal() {
    if (head == NULL || head->next == NULL) return;
    Stu* p, * q;
    int flag;
    for (p = head; p != NULL; p = p->next) {
        flag = 0;
        for (q = head; q->next != NULL; q = q->next) {
            if (q->total < q->next->total) {
                // 交换内容，不交换节点
                char tid[20], tname[30];
                float ta, th, tg, tm, tf, tt;
                strcpy(tid, q->id); strcpy(tname, q->name);
                ta = q->attend; th = q->homework; tg = q->groupWork;
                tm = q->mid; tf = q->final; tt = q->total;

                strcpy(q->id, q->next->id); strcpy(q->name, q->next->name);
                q->attend = q->next->attend; q->homework = q->next->homework;
                q->groupWork = q->next->groupWork; q->mid = q->next->mid;
                q->final = q->next->final; q->total = q->next->total;

                strcpy(q->next->id, tid); strcpy(q->next->name, tname);
                q->next->attend = ta; q->next->homework = th;
                q->next->groupWork = tg; q->next->mid = tm;
                q->next->final = tf; q->next->total = tt;
                flag = 1;
            }
        }
        if (!flag) break;
    }
    printf("按总评成绩降序排序完成！\n");
}

// 统计：人数、平均分
void stat() {
    Stu* p = head;
    int cnt = 0;
    float sum = 0;
    while (p != NULL) {
        cnt++;
        sum += p->total;
        p = p->next;
    }
    if (cnt == 0) {
        printf("没有学生数据，无法统计！\n");
        return;
    }
    printf("学生总数：%d，总评平均分：%.2f\n", cnt, sum / cnt);
}

// 菜单
void menu() {
    printf("\n===== 学生成绩管理系统 =====\n");
    printf("1. 添加学生\n");
    printf("2. 按学号查询学生\n");
    printf("3. 修改学生成绩\n");
    printf("4. 删除学生\n");
    printf("5. 显示全部学生\n");
    printf("6. 按总评降序排序\n");
    printf("7. 统计人数与平均分\n");
    printf("8. 保存数据到文件\n");
    printf("9. 从文件加载数据\n");
    printf("0. 退出系统\n");
    printf("============================\n");
    printf("请输入功能编号：");
}

int main() {
    int op;
    char id[20], name[30];
    float a, h, g, m, f;
    const char* file = "score.txt";

    printf("是否先加载文件数据？(1是 0否):");
    scanf("%d", &op);
    if (op == 1) loadFromFile(file);

    while (1) {
        menu();
        scanf("%d", &op);
        switch (op) {
        case 1:
            printf("学号 姓名 出勤 作业 小组作业 期中 期末：");
            scanf("%s %s %f %f %f %f %f", id, name, &a, &h, &g, &m, &f);
            addStu(createStu(id, name, a, h, g, m, f));
            printf("添加成功！\n");
            break;
        case 2:
            printf("输入要查询学号：");
            scanf("%s", id);
            {
                Stu* res = searchById(id);
                if (res == NULL) printf("未找到\n");
                else printStu(res);
            }
            break;
        case 3:
            printf("输入要修改学号：");
            scanf("%s", id);
            if (modifyStu(id)) printf("修改成功！\n");
            else printf("未找到\n");
            break;
        case 4:
            printf("输入要删除学号：");
            scanf("%s", id);
            if (delStu(id)) printf("删除成功！\n");
            else printf("未找到\n");
            break;
        case 5:
            printAll();
            break;
        case 6:
            sortByTotal();
            break;
        case 7:
            stat();
            break;
        case 8:
            saveToFile(file);
            break;
        case 9:
            loadFromFile(file);
            break;
        case 0:
            printf("程序退出\n");
            return 0;
        default:
            printf("输入编号无效！\n");
        }
    }
    return 0;
}
