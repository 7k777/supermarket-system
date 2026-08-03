#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct employee {
    int id;
    char name[20];
    int age;
    int worktime;
    char sex;
    char marriage[10];
    int grade;
    float wage;
    int tired;
} e[100];
struct wupin {
    char id[20];
    char name[20];
    char produce[20];
    float price;
    int number;
} j[1000];


int wgeshu = 0;
int employeeCount = 0;
int next_id = 1;
FILE *fp;

int get_max_id();
void save();
void load();
void addEmployee();
void displayAll();
void staffSystem();
void goodsSystem();
void mainSystem();
void wx(int start, int end);

int wdu();
void chachong(int i);
void wtianjia();
void wilulian();
void wupinzhucaidan();
void denglu();
void xiugai();
void wbaocun();
void chaxun();
void shanchu();
void tongji(); 


int get_max_id() {
    FILE *f = fopen("sms.txt", "r");
    if (!f) return 0;
    int max_id = 0;
    struct employee tmp;
    while(fscanf(f, "%d %s %d %d %c %s %d %f %d",
              &tmp.id, tmp.name, &tmp.age,
              &tmp.worktime, &tmp.sex, tmp.marriage,
              &tmp.grade, &tmp.wage, &tmp.tired) == 9) {
        if(tmp.id > max_id) max_id = tmp.id;
    }
    fclose(f);
    return max_id;
}
void save() {
    if ((fp = fopen("sms.txt", "w")) == NULL) {
        printf("文件保存失败\n");
        return;
    }
    for (int i = 0; i < employeeCount; i++) {
        fprintf(fp, "%d %s %d %d %c %s %d %.2f %d\n",
                e[i].id, e[i].name, e[i].age,
                e[i].worktime, e[i].sex, e[i].marriage,
                e[i].grade, e[i].wage,
                e[i].tired);
    }
    fclose(fp);
    printf("数据已保存！\n");
}
void load() {
    if ((fp = fopen("sms.txt", "r")) == NULL) return;
    employeeCount = 0;
    while (fscanf(fp, "%d %s %d %d %c %s %d %f %d",
              &e[employeeCount].id, e[employeeCount].name, &e[employeeCount].age,
              &e[employeeCount].worktime, &e[employeeCount].sex, e[employeeCount].marriage,
              &e[employeeCount].grade, &e[employeeCount].wage,
              &e[employeeCount].tired) == 9 && employeeCount < 100) {
        employeeCount++;
    }
    next_id = get_max_id() + 1;
    fclose(fp);
}

void wx(int start, int end) {
    FILE *fp = fopen("wupin.txt", "a");
    if (fp) {
        for (int i = start; i < end; i++) {
            fwrite(&j[i], sizeof(j[i]), 1, fp);
        }
        fclose(fp);
    }
}

int wdu() {
    FILE *fp = fopen("wupin.txt", "r");
    if (fp) {
        wgeshu = 0;
        while (fread(&j[wgeshu], sizeof(j[wgeshu]), 1, fp) == 1) {
            wgeshu++;
        }
        fclose(fp);
    }
    return wgeshu;
}


void wbaocun(){
    FILE*fp=fopen("wupin.txt","w");
    if(fp){
        for(int i=0;i<wgeshu;i++){
            fwrite(&j[i],sizeof(j[i]),1,fp);
        }
        fclose(fp);
    }
} 

void chachong(int i) {
    for (int x = 0; x < i; x++) {
        if (strcmp(j[x].id, j[i].id) == 0) {
            printf("编号重复，请输入新的编号：");
            scanf("%s", j[i].id);
            chachong(i);
            return;
        }
    }
}



void addEmployee() {
    int num;
    printf("请输入要添加职工的数量: ");
    scanf("%d", &num);
    if(num <= 0 || employeeCount+num > 100) {
        printf("输入无效!\n");
        return;}
    int original_count = employeeCount;
    int original_id = next_id;
    for(int i=0; i<num; i++) {
        struct employee newEmp;
        newEmp.id = next_id++;
        printf("\n请输入第%d位员工信息:\n", i+1);
        printf("姓名: "); scanf("%s", newEmp.name);
        printf("年龄: "); scanf("%d", &newEmp.age);
        printf("工龄: "); scanf("%d", &newEmp.worktime);
        printf("性别(M/F): "); scanf(" %c", &newEmp.sex);
        printf("婚姻: "); scanf("%s", newEmp.marriage);
        printf("级别: "); scanf("%d", &newEmp.grade);
        printf("工资: "); scanf("%f", &newEmp.wage);
        printf("在职(1/0): "); scanf("%d", &newEmp.tired);
        e[employeeCount++] = newEmp;
    }
    printf("是否保存(Y/N)? ");
    char choice;
    scanf(" %c", &choice);
    if(choice == 'Y' || choice == 'y') {
        save(); 
    } else {
        employeeCount = original_count;
        next_id = original_id;
    }
}



void wtianjia() {
    int geshu;
    printf("请输入要添加物品的个数");
    scanf("%d", &geshu);
    int start = wgeshu;

    for (int i = start; i < start + geshu; i++) {
        printf("\n请输入第%d个商品的详细信息：\n", i - start + 1);
        
        printf("编号：");
        scanf("%s", j[i].id);
        chachong(i);
        
        printf("商品名称：");
        scanf("%s", j[i].name);
        
        printf("商品产地：");
        scanf("%s", j[i].produce);
        
        printf("商品价格");
        scanf("%f", &j[i].price);
        
        printf("商品数量");
        scanf("%d", &j[i].number);
        
        wgeshu++;
    }

    printf("\n是否保存：（Y）或（N） ");
    char xuanze;
    scanf(" %c", &xuanze);
    if (xuanze == 'Y' || xuanze == 'y') {
        wx(start, start + geshu);
        printf("保存成功！\n");
    } else {
        wgeshu = start; 
        printf("已取消保存。\n");
    }
    
}

void displayAll() {
    if (employeeCount == 0) {
        printf("没有职工信息。\n");
        return;
    }
    printf("\nID 姓名  年龄 工龄 性别 婚姻 级别 工资    在职\n");
    printf("----------------------------------------------------\n");
    for (int i = 0; i < employeeCount; i++) {
    	if(e[i].id!=-1){
            printf("%-3d %-6s %-4d %-4d %-4c %-6s %-4d %-8.2f %s\n",
               e[i].id, e[i].name, e[i].age,
               e[i].worktime, e[i].sex, e[i].marriage,
               e[i].grade, e[i].wage,
               e[i].tired ? "是" : "否");
            }
    }
}
void wilulian() {
    wdu();
    printf("\n%-10s%-10s%-10s%-10s%-10s\n","编号","名称","产地","价格","数量");
    for (int i = 0; i < wgeshu; i++) {
        printf("%-10s%-10s%-10s%-10.2f%-10d\n", j[i].id, j[i].name, j[i].produce, j[i].price, j[i].number);
    }
}


void modifyEmployee() {
    int found = -1;
    char search[20];
    int choice;
    char confirm;
    printf("\n请输入要修改员工的ID或姓名: ");
    scanf("%s", search);
    for(int i = 0; i < employeeCount; i++) {
        if(strcmp(search, e[i].name) == 0 || atoi(search) == e[i].id) {
            found = i;
            break;
        }
    }
    if(found == -1) {
        printf("员工不存在！\n");
        return;
    }
    printf("\n当前员工信息：");
    printf("\nID:%d 姓名:%s 年龄:%d 工龄:%d", 
          e[found].id, e[found].name, e[found].age, e[found].worktime);
    printf("\n性别:%c 婚姻:%s 级别:%d 工资:%.2f 在职:%s", 
          e[found].sex, e[found].marriage, e[found].grade, 
          e[found].wage, e[found].tired ? "是" : "否");
    do {
        printf("\n\n请选择要修改的信息：");
        printf("\n1.修改姓名 2.修改年龄 3.修改工龄 4.修改性别");
        printf("\n5.修改婚姻 6.修改级别 7.修改工资 8.修改在职");
        printf("\n请选择(1-8): ");
        scanf("%d", &choice);
        switch(choice) {
            case 1: printf("请输入修改后的职工姓名: "); scanf("%s", e[found].name); break;
            case 2: printf("请输入修改后的职工年龄: "); scanf("%d", &e[found].age); break;
            case 3: printf("请输入修改后的职工的工龄: "); scanf("%d", &e[found].worktime); break;
            case 4: printf("请输入修改后的职工的性别(M/F): "); scanf(" %c", &e[found].sex); break;
            case 5: printf("请输入修改后的职工的婚姻: "); scanf("%s", e[found].marriage); break;
            case 6: printf("请输入修改后的职工的级别: "); scanf("%d", &e[found].grade); break;
            case 7: printf("请输入修改后的职工的工资: "); scanf("%f", &e[found].wage); break;
            case 8: printf("请输入修改后的职工的离职(1/0): "); scanf("%d", &e[found].tired); break;
            default: printf("无效选项\n");
        }
        printf("\n是否继续修改？(Y/N): ");
        scanf(" %c", &confirm);
    } while(confirm == 'Y' || confirm == 'y');
    printf("\n是否确认修改并保存信息？(Y/N): ");
    scanf(" %c", &confirm);
    if(confirm == 'Y' || confirm == 'y') {
        save();
        printf("修改已保存！\n");
    } else {
        printf("\n是否重新修改？(Y/N): ");
        scanf(" %c", &confirm);
        if(confirm == 'Y' || confirm == 'y') {
            modifyEmployee();
        } else {
            printf("修改已取消\n");
        }
    }
}

void xiugai() {
  char id[20]; 
  printf("请输入需要修改的商品id或名称:\n");
  scanf("%s", id);
  
  wdu();
  int found = -1;
  for (int i = 0;i<wgeshu;i++){
      if(strcmp(j[i].id,id)==0){
          found = i;
          break;
      }
  }
  if (found == -1){
      printf("未找到该商品！\n");
      return; 
  }
  printf("\n当前商品信息：\n");
    printf("编号：%s\n", j[found].id);
    printf("名称：%s\n", j[found].name);
    printf("产地：%s\n", j[found].produce);
    printf("价格%.2f\n", j[found].price);
    printf("数量：%d\n", j[found].number);

    printf("\n请选择要修改的项：\n");
    printf("1.编号 2.名称 3.产地 4.价格 5.数量\n");
    int choice;
    scanf("%d", &choice);

    switch(choice) {
        case 1:
            printf("请输入新编号：");
            scanf("%s", j[found].id);
            chachong(found); 
            break;
        case 2:
            printf("请输入新商品名称：");
            scanf("%s", j[found].name);
            chachong(found);
            break;
        case 3:
            printf("请输入新产地：");
            scanf("%s", j[found].produce);
            chachong(found);
            break;
        case 4:
            printf("请输入新价格");
            scanf("%f", &j[found].price);
            chachong(found);
            break;
        case 5:
            printf("请输入新数量");
            scanf("%d", &j[found].number);
            chachong(found);
            break;
        default:
            printf("无效选项！\n");
            return;
    }

    printf("是否保存修改？(Y/N) ");
    char xuanze;
    scanf(" %c", &xuanze);
    if (xuanze == 'Y' || xuanze == 'y') {
        wbaocun();
        printf("修改已保存！\n");
    } else {
        wdu(); 
        printf("修改已取消\n");
    }
}


void deleteEmployee() {
    int choice;
    while(1) {
        printf("1.按ID或姓名删除\n");
        printf("2.按离职删除\n");
        printf("3.返回\n");
        printf("请选择: ");
        scanf("%d", &choice);
        if(choice == 3) {
            return;
        }
        int toDelete[100] = {0};
        int deleteCount = 0;     
        if(choice == 1) {
            char input[20];
            printf("请输入要删除的ID或姓名: ");
            scanf("%s", input);
            int isNumber = 1;
            for(int i = 0; input[i] != '\0'; i++) {
                if(input[i] < '0' || input[i] > '9') {
                    isNumber = 0;
                    break;
                }
            }
            for(int i = 0; i < employeeCount; i++) {
                if((isNumber && e[i].id == atoi(input)) || 
                   (!isNumber && strcmp(e[i].name, input) == 0)) {
                    toDelete[deleteCount] = i;
                    deleteCount++;
                }
            }
        } 
        else if(choice == 2) {
            for(int i = 0; i < employeeCount; i++) {
                if(e[i].tired == 0) {
                    toDelete[deleteCount] = i;
                    deleteCount++;
                }
            }
        }
        if(deleteCount == 0) {
            printf("\n没有找到信息，请重新输入\n");
            continue;
        }
        printf("\n找到的员工（共%d人）：\n", deleteCount);
        printf("ID  姓名   年龄 工龄 性别 婚姻  级别 工资    在职\n");
        printf("------------------------------------------------\n");
        for(int i = 0; i < deleteCount; i++) {
            int idx = toDelete[i];
            printf("%-4d%-6s%-5d%-5d%-4c%-6s%-5d%-7.2f%s\n",
                  e[idx].id, e[idx].name, e[idx].age,
                  e[idx].worktime, e[idx].sex, e[idx].marriage,
                  e[idx].grade, e[idx].wage,
                  e[idx].tired ? "是" : "否");
        }
        printf("\n确认删除这些信息吗？");
        char confirm;
        scanf(" %c", &confirm);
        if(confirm == 'Y' || confirm == 'y') {
            for(int i = deleteCount-1; i >= 0; i--) {
                int idx = toDelete[i];
                for(int j = idx; j < employeeCount-1; j++) {
                    e[j] = e[j+1];
                }
                employeeCount--;
            }
            save();
            printf("\n删除成功\n");
            printf("\n当前职工列表:\n");
            displayAll();
            printf("\n按任意键返回主菜单...");
            getchar(); getchar();
            return;
        } else {
            printf("\n取消删除操作\n");
        }
    }
}
void shanchu(){
  int choice;
printf("\n请选择删除方式：");
printf("\n1.按ID删除\n2.按名称删除\n3.按产地删除\n4.返回\n");
scanf("%d", &choice);

wdu();
char target[20];
int indices[1000]; 
int count = 0;

switch(choice) {
    case 1:
        printf("请输入要删除的商品ID：");
        scanf("%s", target);
        for (int i = 0; i < wgeshu; i++) {
            if (strcmp(j[i].id, target) == 0) {
                indices[count++] = i;
            }
        }
    printf("找到共%d条记录：\n", count);
    for (int i = 0; i < count; i++) {
    int idx = indices[i];
    printf("\n%-10s%-10s%-10s%-10s%-10s\n","编号","名称","产地","价格","数量");
    printf("%d: %s\t%s\t%s\t%.2f\t%d\n", i+1, j[idx].id, j[idx].name, j[idx].produce, j[idx].price, j[idx].number);
}
        break;
    case 2:
        printf("请输入要删除的商品名称：");
        scanf("%s", target);
        for (int i = 0; i < wgeshu; i++) {
            if (strcmp(j[i].name, target) == 0) {
                indices[count++] = i;
            }
        }
   printf("找到共%d条记录：\n", count);
   for (int i = 0; i < count; i++) {
    int idx = indices[i];
    printf("\n%-10s%-10s%-10s%-10s%-10s\n","编号","名称","产地","价格","数量");
    printf("%d: %s\t%s\t%s\t%.2f\t%d\n", i+1, j[idx].id, j[idx].name, j[idx].produce, j[idx].price, j[idx].number);
}
        break;
    case 3:
        printf("请输入要删除的产地：");
        scanf("%s", target);
        for (int i = 0; i < wgeshu; i++) {
            if (strcmp(j[i].produce, target) == 0) {
                indices[count++] = i;
            }
        }
    printf("找到共%d条记录：\n", count);
    for (int i = 0; i < count; i++) {
    int idx = indices[i];
    printf("\n%-10s%-10s%-10s%-10s%-10s\n","编号","名称","产地","价格","数量");
    printf("%d: %s\t%s\t%s\t%.2f\t%d\n", i+1, j[idx].id, j[idx].name, j[idx].produce, j[idx].price, j[idx].number);
}
        break;
    case 4:
        return;
    default:
        printf("无效选项！\n");
        return;
}

if (count == 0) {
    printf("未找到匹配记录\n");
    return;
}


printf("找到共%d条记录：\n", count);
for (int i = 0; i < count; i++) {
    int idx = indices[i];
    printf("%d: %s\t%s\t%s\t%.2f\t%d\n", i+1, j[idx].id, j[idx].name, j[idx].produce, j[idx].price, j[idx].number);
}

printf("是否确认删除以上记录？(Y/N) ");
char confirm;
scanf(" %c", &confirm);
if (confirm == 'Y' || confirm == 'y') {
   
    for (int i = count - 1; i >= 0; i--) {
        int idx = indices[i];
        memmove(&j[idx], &j[idx+1], (wgeshu - idx - 1) * sizeof(struct wupin));
        wgeshu--;
    }
    wbaocun();
    printf("成功删除%d条记录！\n", count);
} else {
    printf("删除操作已取消\n");
}
}


void searchEmployee() {
    int choice;
    do {
        printf("\n=== 员工信息查询 ===\n");
        printf("1.按ID或姓名查询\n");
        printf("2.按性别查询\n");
        printf("3.按婚姻状况查询\n");
        printf("4.按级别范围查询\n");
        printf("5.返回\n");
        printf("请选择操作：");
        scanf("%d", &choice);
        int foundIndexes[100];
        int foundCount = 0;
        switch(choice) {
            case 1: {
                char input[20];
                printf("请输入ID或姓名：");
                scanf("%s", input);
                int searchId = atoi(input);
                int isNumber = (searchId != 0 || input[0] == '0');
                for(int i = 0; i < employeeCount; i++) {
                    if((isNumber && e[i].id == searchId) || 
                       (!isNumber && strcmp(e[i].name, input) == 0)) {
                        foundIndexes[foundCount++] = i;
                    }
                }
                break;
            }
            case 2: {
                char sex[5];
                printf("请输入性别M/F：");
                scanf("%s", sex);
                
                for(int i = 0; i < employeeCount; i++) {
                    if(e[i].sex == sex[0]) {
                        foundIndexes[foundCount++] = i;
                    }
                }
                break;
            }
            case 3: {
                int mChoice;
                printf("1.已婚\n2.未婚\n请选择：");
                scanf("%d", &mChoice);
                
                char target[10];
				if (mChoice == 1){
					strcpy(target,"已婚");
				}else{
					strcpy(target,"未婚");
				}
                for(int i = 0; i < employeeCount; i++) {
                    if(strcmp(e[i].marriage, target) == 0) {
                        foundIndexes[foundCount++] = i;
                    }
                }
                break;
            }
            
            case 4: { 
                int min, max;
                printf("请输入级别范围（最小 最大）：");
                scanf("%d %d", &min, &max);
                
                for(int i = 0; i < employeeCount; i++) {
                    if(e[i].grade >= min && e[i].grade <= max) {
                        foundIndexes[foundCount++] = i;
                    }
                }
                break;
            }
            case 5:
                return;
            
            default:
                printf("输入有误");
                while(getchar() != '\n'); 
                continue;
        }
        if(foundCount > 0) {
            printf("\n查询结果（共%d条）：\n", foundCount);
            printf("ID 姓名  年龄 工龄 性别 婚姻 级别 工资    在职\n");
            printf("----------------------------------------------------\n");
            for(int i = 0; i < foundCount; i++) {
                int idx = foundIndexes[i];
                printf("%-3d %-6s %-4d %-4d %-4c %-6s %-4d %-8.2f %s\n",
                       e[idx].id, e[idx].name, e[idx].age,
                       e[idx].worktime, e[idx].sex, e[idx].marriage,
                       e[idx].grade, e[idx].wage,
                       e[idx].tired ? "是" : "否");
            }
        } else {
            printf("\n没有找到信息，请重新输入！");
        }
    } while(1);
}
void chaxun(){
    int choice;
    do{
    printf("\n请选择查询方式：");
    printf("\n1.按ID查询\n2.按名称查询\n3.按价格范围查询\n4.查看需要补货的商品查询\n5.返回\n");
    scanf("%d", &choice);
    

int count = 0;
char target[20];
float min_price, max_price;

wdu();

switch(choice) {
    case 1:
        printf("请输入要查询的商品ID：");
        scanf("%s", target);
        printf("%-10s%-10s%-10s%-10s%-6s\n", "编号", "名称", "产地", "价格", "数量");
        for (int i = 0; i < wgeshu; i++) {
            if (strcmp(j[i].id, target) == 0) {
                printf("%-10s%-10s%-10s%-10.2f%-10d\n", j[i].id, j[i].name, j[i].produce, j[i].price, j[i].number);
                count++;
            }
        }
        break;
    case 2:
        printf("请输入要查询的商品名称：");
        scanf("%s", target);
        printf("%-10s%-10s%-10s%-10s%-6s\n", "编号", "名称", "产地", "价格", "数量");
        for (int i = 0; i < wgeshu; i++) {
            if (strcmp(j[i].name, target) == 0) {
                printf("%-10s%-10s%-10s%-10.2f%-10d\n", j[i].id, j[i].name, j[i].produce, j[i].price, j[i].number);
                count++;
            }
        }
        break;
    case 3:
        printf("请输入最低的单价：");
        scanf("%f", &min_price);
        printf("请输入最高的单价：");
        scanf("%f", &max_price);
        printf("%-10s%-10s%-10s%-10s%-6s\n", "编号", "名称", "产地", "价格", "数量");
        for (int i = 0; i < wgeshu; i++) {
            if (j[i].price >= min_price && j[i].price <= max_price) {
                printf("%-10s%-10s%-10s%-10.2f%-10d\n", j[i].id, j[i].name, j[i].produce, j[i].price, j[i].number);
                count++;
            }
        }
        break;
    case 4: 
        printf("需要补货的商品清单：\n");
        printf("%-10s%-10s%-10s%-10s%-6s\n", "编号", "名称", "产地", "价格", "数量");
            for(int i=0; i<wgeshu; i++) {
                if(j[i].number == 0) {
                    printf("%-10s%-10s%-10s%-10.2f%-6d\n",j[i].id, j[i].name, j[i].produce, j[i].price, j[i].number);
                    count++;
                }
            }
            if(count == 0) {
                printf("当前没有缺货商品\n");
            }
            break;
        case 5:
            return;
        default:
            printf("无效选项！\n");
    }
    printf("共找到%d条记录\n", count);
}while(choice!=5);
}



void statistics() {
    int choice;
    while(1) {
        printf("\n=== 统计功能 ===\n");
        printf("1.按工资升序显示\n");
        printf("2.显示最高级别职工\n");
        printf("3.返回主菜单\n");
        printf("请选择操作: ");
        scanf("%d", &choice);
        if(choice == 3) return;
        struct employee temp; 
        int i, j;
        switch(choice) {
            case 1:
                for(i = 0; i < employeeCount-1; i++) {
                    for(j = 0; j < employeeCount-1-i; j++) {
                        if(e[j].wage > e[j+1].wage) {
                            temp = e[j];
                            e[j] = e[j+1];
                            e[j+1] = temp;
                        }
                    }
                }
                printf("\n按工资升序显示:\n");
                displayAll();
                break;
            case 2: {
                int maxGrade = 0;
                for(i = 0; i < employeeCount; i++) {
                    if(e[i].grade > maxGrade) {
                        maxGrade = e[i].grade;
                    }
                }
                printf("\n最高级别(%d)的职工:\n", maxGrade);
                printf("ID  姓名   年龄 工龄 性别 婚姻  级别\n");
                printf("-----------------------------------\n");
                for(i = 0; i < employeeCount; i++) {
                    if(e[i].grade == maxGrade) {
                        printf("%-4d%-6s%-5d%-5d%-4c%-6s%-5d\n",
                              e[i].id, e[i].name, e[i].age,
                              e[i].worktime, e[i].sex, 
                              e[i].marriage, e[i].grade);
                    }
                }
                break;
            }
            default:
                printf("输入错误，请重新选择!\n");
        }
        printf("\n按任意键返回...");
        getchar(); getchar();
    }
}
void tongji() {
    int choice;
    do {
    printf("\n=== 商品统计功能 ===");
    printf("\n1. 价格降序排列");
    printf("\n2. 显示最低库存商品");
    printf("\n3. 返回主菜单");
    printf("\n请选择操作：");
    scanf("%d", &choice);

    wdu();

    switch(choice) {
    case 1: {  
    if(wgeshu == 0) {
    printf("\n当前没有商品数据！\n");
    break;
    }

    struct wupin temp[wgeshu];
    memcpy(temp, j, sizeof(struct wupin)*wgeshu);
    for(int i=0; i<wgeshu-1; i++) {
    for(int k=0; k<wgeshu-i-1; k++) {
    if(temp[k].price < temp[k+1].price) {
    struct wupin t = temp[k];
    temp[k] = temp[k+1];
    temp[k+1] = t;
            }
        }
    }

    printf("\n价格降序排列：\n");
    printf("%-15s%-15s%-15s%-10s%-10s\n","编号","名称","产地","价格","数量");
    for(int i=0; i<wgeshu; i++) {printf("%-15s%-15s%-15s%-10.2f%-10d\n",temp[i].id, temp[i].name, temp[i].produce,temp[i].price, temp[i].number);
    }
    break;
    }

    case 2: {
    if(wgeshu == 0) {
    printf("\n当前没有商品数据！\n");
    break;
    }
    int min_wupinshu = j[0].number;
    for(int i=1; i<wgeshu; i++) {
    if(j[i].number < min_wupinshu) {min_wupinshu = j[i].number;
    }
    }
    printf("\n最低库存为%d个，相关商品如下：\n", min_wupinshu);
    printf("%-15s%-15s%-15s%-10s%-10s\n","编号","名称","产地","价格","数量");
                
    int count = 0;
    for(int i=0; i<wgeshu; i++) {
    if(j[i].number == min_wupinshu) {
    printf("%-15s%-15s%-15s%-10.2f%-10d\n",j[i].id, j[i].name, j[i].produce,j[i].price, j[i].number);
    count++;
    }
    }
    printf("共找到%d个最低库存商品\n", count);
    break;
    }

    case 3:
    return; 
    default:
    printf("\n输入无效，请重新选择\n");
    }
    } while(choice != 3);
}

void staffSystem() {
    int choice;
    while (1) {
        printf("\n*********************************************\n");
        printf("*                                          *\n");
        printf("*       欢迎使用本职工信息管理系统         *\n");
        printf("*1.添加职工信息        2.全部显示职工信息  *\n");
        printf("*3.查询职工信息        4.修改职工信息      *\n");
        printf("*5.删除职工信息        6.统计职工信息      *\n");
        printf("*7.返回                                    *\n"); 
		printf("*            请输入相应数字:               *\n");
        printf("*********************************************\n");
        printf("*                                          *\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1: addEmployee(); break;
            case 2: displayAll(); break;
            case 3: searchEmployee();break;
            case 4: modifyEmployee();break;
            case 5: deleteEmployee();break;
            case 6: statistics();break;
            case 7: save(); return; 
            default: printf("无效选项，请重新输入！\n");
        }
    }
}
void wupinzhucaidan(){
    int choice;
    do {
        printf("**********************************************");
        printf("\n\t--- 欢迎使用商品管理系统 ---\n");
        printf("1. 新购物品录入        2. 商品信息修改\n");
        printf("3. 商品信息查询        4. 全部列表\n");
        printf("5. 商品信息删除        6. 商品统计\n");
        printf("7. 退出\n");
        printf("请输入选择编号：\n");
        printf("**********************************************\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1: wtianjia(); break;
            case 2: xiugai(); break;
            case 3: chaxun();break; 
            case 4: wilulian(); break;
            case 5: shanchu();break; 
            case 6: tongji();break; 
            case 7: printf("退出商品管理系统！\n"); break;
            default: printf("无效选项，请重新输入！\n");
        }
    } while (choice != 7);
}

void mainSystem() {
    char username[20], password[20];
    int attempts = 0;
    while (attempts < 3) {
        printf("\n=== 超市管理系统登录 ===\n");
        printf("用户名: ");
        scanf("%s", username);
        printf("密码: ");
        scanf("%s", password);
        if (strcmp(username, "staff") == 0 && strcmp(password, "123") == 0) {
            staffSystem();
            attempts = 0;
        } else if (strcmp(username, "goods") == 0 && strcmp(password, "456") == 0) {
            wupinzhucaidan();
            attempts = 0; 
        } else {
            attempts++;
            if (attempts < 3) {
                printf("用户名或密码错误，请重新输入!\n");
            } else {
                exit(0);
            }
        }
    }
}
int main() {
    load();
    while(1) {
    mainSystem();
    }
    return 0;
}
