//
// Created by 罗家淳 on 25-9-27.
//
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define FILENAME "students.dat"

// 结构体定义
typedef struct {
    int id;
    char name[50];
    float score;
    char grade;
} Student;

Student students[MAX_STUDENTS];
int studentCount = 0;

// 函数声明
void loadFromFile();
void saveToFile();
void addStudent();
void displayAllStudents();
void searchStudent();
void updateStudent();
void deleteStudent();
void generateReport();
char calculateGrade(float score);
void showMenu();

int main() {
    loadFromFile();

    int choice;
    do {
        showMenu();
        printf("请选择操作 (1-7): ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addStudent(); break;
            case 2: displayAllStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: generateReport(); break;
            case 7:
                saveToFile();
                printf("数据已保存，程序退出！\n");
                break;
            default:
                printf("无效选择，请重新输入！\n");
        }
        printf("\n");
    } while(choice != 7);

    return 0;
}

void loadFromFile() {
    FILE *file = fopen(FILENAME, "rb");
    if (file == NULL) {
        printf("未找到数据文件，将创建新文件。\n");
        return;
    }

    studentCount = fread(students, sizeof(Student), MAX_STUDENTS, file);
    fclose(file);
    printf("成功加载 %d 条学生记录\n", studentCount);
}

void saveToFile() {
    FILE *file = fopen(FILENAME, "wb");
    if (file == NULL) {
        printf("保存文件失败！\n");
        return;
    }

    fwrite(students, sizeof(Student), studentCount, file);
    fclose(file);
    printf("数据保存成功！\n");
}

void addStudent() {
    if (studentCount >= MAX_STUDENTS) {
        printf("学生数量已达上限！\n");
        return;
    }

    Student newStudent;
    printf("请输入学生ID: ");
    scanf("%d", &newStudent.id);
    printf("请输入学生姓名: ");
    scanf("%s", newStudent.name);
    printf("请输入学生成绩: ");
    scanf("%f", &newStudent.score);

    newStudent.grade = calculateGrade(newStudent.score);
    students[studentCount] = newStudent;
    studentCount++;

    printf("学生添加成功！\n");
}

void displayAllStudents() {
    if (studentCount == 0) {
        printf("暂无学生记录！\n");
        return;
    }

    printf("\n%-10s %-20s %-10s %-10s\n", "ID", "姓名", "成绩", "等级");
    printf("------------------------------------------------\n");
    for (int i = 0; i < studentCount; i++) {
        printf("%-10d %-20s %-10.2f %-10c\n",
               students[i].id, students[i].name, students[i].score, students[i].grade);
    }
}

void searchStudent() {
    int id;
    printf("请输入要查找的学生ID: ");
    scanf("%d", &id);

    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == id) {
            printf("\n找到学生信息:\n");
            printf("ID: %d\n", students[i].id);
            printf("姓名: %s\n", students[i].name);
            printf("成绩: %.2f\n", students[i].score);
            printf("等级: %c\n", students[i].grade);
            return;
        }
    }
    printf("未找到ID为 %d 的学生！\n", id);
}

void updateStudent() {
    int id;
    printf("请输入要修改的学生ID: ");
    scanf("%d", &id);

    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == id) {
            printf("请输入新的姓名: ");
            scanf("%s", students[i].name);
            printf("请输入新的成绩: ");
            scanf("%f", &students[i].score);
            students[i].grade = calculateGrade(students[i].score);
            printf("学生信息更新成功！\n");
            return;
        }
    }
    printf("未找到ID为 %d 的学生！\n", id);
}

void deleteStudent() {
    int id;
    printf("请输入要删除的学生ID: ");
    scanf("%d", &id);

    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == id) {
            for (int j = i; j < studentCount - 1; j++) {
                students[j] = students[j + 1];
            }
            studentCount--;
            printf("学生删除成功！\n");
            return;
        }
    }
    printf("未找到ID为 %d 的学生！\n", id);
}

void generateReport() {
    if (studentCount == 0) {
        printf("暂无学生记录！\n");
        return;
    }

    float sum = 0, maxScore = students[0].score, minScore = students[0].score;
    int excellent = 0, good = 0, pass = 0, fail = 0;

    for (int i = 0; i < studentCount; i++) {
        sum += students[i].score;
        if (students[i].score > maxScore) maxScore = students[i].score;
        if (students[i].score < minScore) minScore = students[i].score;

        switch(students[i].grade) {
            case 'A': excellent++; break;
            case 'B': good++; break;
            case 'C': pass++; break;
            case 'D': fail++; break;
        }
    }

    printf("\n=== 成绩统计报告 ===\n");
    printf("总学生数: %d\n", studentCount);
    printf("平均成绩: %.2f\n", sum / studentCount);
    printf("最高分: %.2f\n", maxScore);
    printf("最低分: %.2f\n", minScore);
    printf("优秀(A): %d人\n", excellent);
    printf("良好(B): %d人\n", good);
    printf("及格(C): %d人\n", pass);
    printf("不及格(D): %d人\n", fail);
}

char calculateGrade(float score) {
    if (score >= 90) return 'A';
    else if (score >= 80) return 'B';
    else if (score >= 60) return 'C';
    else return 'D';
}

void showMenu() {
    printf("\n=== 学生成绩管理系统 ===\n");
    printf("1. 添加学生\n");
    printf("2. 显示所有学生\n");
    printf("3. 查找学生\n");
    printf("4. 修改学生信息\n");
    printf("5. 删除学生\n");
    printf("6. 生成统计报告\n");
    printf("7. 退出系统\n");
    printf("========================\n");
}