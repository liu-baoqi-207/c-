#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//药品信息结构体
typedef struct medicine
{
	int id;//药品码
	char name[20];//药品名称
	int number;//药品数量
	int price;//药品价格
	struct medicine* next;//储存指向下一个节点的指针
}medicine;

//用户信息结构体
typedef struct user {
	char name[20];
	char password[10];
	int phone_number;
	struct user* next;
}user;

//函数声明模块开始（写一个声明一个）
int get_list_length(medicine* head);//链表长度计算（辅助函数）
void swap_medicine(medicine* a, medicine* b);//交换节点数据
void save_medicine(medicine* head);//储存现有数据
medicine* read_medicine();//读取数据
medicine* creatnode(int id, char name[], int number, int price);//新建节点
medicine* get_new_medicine(medicine* head);//添加新药
void print_medicine(medicine* head);//打印表单
medicine* search_medicine_id(medicine* head, int flag);//id查找具体药物（flag代表是否对查询的文件进行操作，只查询直接flag=0即可）
medicine* search_medicine_name(medicine* head,int flag);//名字查找
medicine* search_medicine_and(medicine* head, int flag);//id+名字复合查找
void change_medicine(medicine* change);//药品信息修改
void delete_medicine(medicine** head);//药品信息删除
medicine* new_in_medicine(medicine* head);//药品信息插入
void simple_statistics(medicine* head);//简单统计
void comprehensive_statistics(medicine* head);//综合统计
medicine* sort_medicine_id(medicine* head);//id排序
medicine* sort_medicine_price(medicine* head);//价格排序
user* creatnode_user(char name[], char password[], int phone_number);//创建用户节点
void save_user(user* head);//储存用户信息
user* read_user();//读取用户信息
user* get_new_user(user* head);//注册函数
user* search_user(user* head);//查找用户信息函数
//函数声明模块结束


//函数模块开始

//交换两节点数据(辅助函数) OK
void swap_medicine(medicine* a, medicine* b) {
	int temp_id = a->id;// 临时存储a节点的所有数据
	int temp_number = a->number;
	int temp_price = a->price;
	char temp_name[20];
	strcpy(temp_name, a->name);
	a->id = b->id;// 把b的数据赋值给a
	strcpy(a->name, b->name);
	a->number = b->number;
	a->price = b->price;
	b->id = temp_id;	// 把临时存储的a数据赋值给b
	strcpy(b->name, temp_name);
	b->number = temp_number;
	b->price = temp_price;
}

// 链表长度计算（辅助函数）OK
int get_list_length(medicine* head) {
	int len = 0;
	medicine* p = head;
	while (p != NULL) {
		len++;
		p = p->next;
	}
	return len;
}

//储存现有数据             OK
void save_medicine(medicine*head){
	FILE* fp = fopen("medicine.txt", "wb");//以二进制只写的方法打开medicine。txt
	if (fp == NULL) { 
		printf("储存文件时打开文件失败！");
		return; }//如果打开失败就返回并报错提醒
	medicine* p = head;
	while (p != NULL) {
		fwrite(p, sizeof(medicine), 1, fp);//向里面写数据
		p = p->next;//移动指针
	}
	fclose(fp);//关闭文件
}

//读取储存的数据
medicine*read_medicine(){
	FILE* fp = fopen("medicine.txt", "rb");//以二进制只读的方法打开文件
	if (fp == NULL) {
		printf("读取文件时打开文件失败！");//打开失败就报错返回
		return NULL;
	}
	medicine* head = NULL;//准备链表头节点
	medicine* tail = NULL;//准备链表尾节点
	medicine m;//准备写入的结构体中转站
	while (fread(&m, sizeof(medicine), 1, fp) == 1) //fread函数的返回值是成功读取的个数，利用这个来判断是否读取完毕
	{
		medicine* node = creatnode(m.id, m.name, m.number, m.price);//把从文件拿到的数据存入节点
		if (head == NULL) {
			head = node;
			tail = node;
		}
		else {
			tail->next = node;
			tail = node;
		}
	}
	fclose(fp);//关闭文件
	return head;//返回头节点的地址
}

//创建链表的一个新节点     OK
medicine* creatnode(int id, char name[], int number, int price)
{
	medicine* newnode = (medicine*)malloc(sizeof(medicine));
	if (newnode == NULL) {
		printf("内存分配失败！\n");
		return;
	}
	newnode->id = id;
	strcpy(newnode->name, name);
	newnode->next = NULL;
	newnode->number = number;
	newnode->price = price;
	return newnode;
}

//查找药物函数（id查找）   OK
medicine* search_medicine_id(medicine* head,int flag) {
	int id, n=0;
	medicine* end[100];//最多储存100个指针
	printf("请输入要查询的药品的id\n");
	scanf("%d", &id);
	if (head == NULL) {
		printf("没有找到该id的药物\n");
		return NULL;
	}
	medicine* p = head;
	printf("编号     药品id     药品名称     药品数量     药品价格\n");
	while (p != NULL) {
		if (p->id == id) {//考虑到可能会有多种结果，所以一直查找，知道链表未
			printf("%d            ", n+1);
			printf("%d            ", p->id);
			printf("%s            ", p->name);
			printf("%d            ", p->number);
			printf("%d\n", p->price);
			end[n] = p;
			n++;
		}
		p = p->next;
	}
	if (n == 0) {
		printf("没有找到该id的药物\n");
		return NULL;
	}
	else {
		printf("共找到%d个符合条件的药品！\n",n);
	}
	if (flag) {
		printf("请选择你要操作的数据：\n");
		scanf("%d", &n);
		n--;
		return end[n];
	}
	else {
		return;
	}
}

//药品查找（药品名查找）   OK
medicine* search_medicine_name(medicine* head,int flag) {
	char name[20],n=0;
	medicine* end[100];//最多储存100个指针
	printf("请输入要查询的药品名:\n");
	scanf("%s", name);
	if (head == NULL) {
		printf("没有找到该id的药物\n");
		return NULL;
	}
	medicine* p = head;
	printf("编号     药品id     药品名称     药品数量     药品价格\n");
	while (p != NULL) {
		if (!strcmp(p->name,name)) {//考虑到可能会有多种结果，所以一直查找，知道链表未
			printf("%d            ", n + 1);
			printf("%d            ", p->id);
			printf("%s            ", p->name);
			printf("%d            ", p->number);
			printf("%d\n", p->price);
			end[n] = p;
			n++;
		}
		p = p->next;
	}
	if (n == 0) {
		printf("没有找到该名称的药物\n");
		return NULL;
	}
	else {
		printf("共找到%d个符合条件的药品！\n", n);
	}
	if (flag) {
		printf("请选择你要操作的数据：\n");
		scanf("%d", &n);
		n--;
		return end[n];
	}
	else {
		return;
	}
}

//id+药品名组合查找函数    OK
medicine* search_medicine_and(medicine* head,int flag) {
	int id,n=0;
	medicine* end[100];
	char name[20];
	printf("请输入要查询的药品的id\n");
	scanf("%d", &id);
	printf("请输入要查询的药品名:\n");
	scanf("%s", name);
	if (head == NULL) {
		printf("没有找到该id的药物\n");
		return NULL;
	}
	medicine* p = head;
	printf("编号     药品id     药品名称     药品数量     药品价格\n");
	while (p != NULL) {
		if (p->id == id&& !strcmp(p->name, name)) {//考虑到可能会有多种结果，所以一直查找，知道链表未
			printf("%d            ", n + 1);
			printf("%d            ", p->id);
			printf("%s            ", p->name);
			printf("%d            ", p->number);
			printf("%d\n", p->price);
			end[n] = p;
			n++;
		}
		p = p->next;
	}
	if (n == 0) {
		printf("没有找到该id的药物\n");
		return NULL;
	}
	else {
		printf("共找到%d个符合条件的药品！\n", n);
	}
	if (flag) {
		printf("请选择你要操作的数据：\n");
		scanf("%d", &n);
		n--;
		return end[n];
	}
	else {
		return;
	}
}

//药品修改函数             OK
void change_medicine(medicine* change) {
	int n, k = 1;
	int id, number, price;
	char name[20];
	while (k) {
		printf("请选择你要修改的选项:\n");
		printf("1.id值\n");
		printf("2.药名\n");
		printf("3.数量\n");
		printf("4.价格\n");
		printf("5.修改完毕\n");
		scanf("%d", &n);
		switch (n)
		{
		case 1:
			printf("请输入新的id值:\n");
			scanf("%d", &id);
			change->id = id;
			break;
		case 2:
			printf("请输入新的药名:\n");
			scanf("%s", name);
			strcpy(change->name, name);
			break;
		case 3:
			printf("请输入新的数量:\n");
			scanf("%d", &number);
			change->number = number;
			break;
		case 4:
			printf("请输入新的价格:\n");
			scanf("%d", &price);
			change->price =	price;
			break;
		case 5:
			k = 0;
			break;
		default:
			printf("请规范输入，谢谢。\n");
		}
	}
}

//药品删除函数             OK
void delete_medicine(medicine** head) {
	int point,n=0,id,choose,ok;
	medicine* p = (*head);
	medicine* behind[100];
	medicine* it[100];
	medicine* prev = NULL;//用来储存前一个节点的地址，方便给behind赋值
	printf("请输入要删除的药品id：\n");
	scanf("%d", &id);
	if (p == NULL) {
		printf("没有找到该id的药物\n");
		return;
	}
	printf("编号     药品id     药品名称     药品数量     药品价格\n");
	while (p != NULL) {
		if (p->id == id) {//考虑到可能会有多种结果，所以一直查找，知道链表未
			printf("%d            ", n + 1);
			printf("%d            ", p->id);
			printf("%s            ", p->name);
			printf("%d            ", p->number);
			printf("%d\n", p->price);
			it[n] = p;
			behind[n] = prev;
			n++;
		}
		prev = p;
		p = p->next;
	}
	if (n == 0) {
		printf("没有找到该id的药物\n");
		return;
	}
	printf("请选择你要操作的数据：\n");
	while (1) { // 循环直到输入正确
		scanf("%d", &choose);
		if (choose >= 1 && choose <= n) {
			break;
		}
		printf("输入错误！请输入1-%d之间的数字：\n", n);
	}
	printf("确认删除吗？\n");
	printf("1.确定      2.取消\n");
	scanf("%d", &ok);
	if (ok == 2) {
		printf("已取消删除！\n");
		return;
	}
	n=choose-1;//拿到了前节点和目标节点，接下来要分情况进行判断
	if (behind[n] == NULL) {// 情况1：删除的是头节点（前驱节点为NULL）
		*head = it[n]->next;
	}
	else {// 情况2：删除的不是头节点
		behind[n]->next = it[n]->next;
	}
	free(it[n]);//释放内存
	it[n] = NULL; // 清空指针，防止野指针
	printf("药品删除成功！\n");
}

//药品录入函数             OK
medicine* get_new_medicine(medicine*head) {
	int id, number, price;//首先定义好各个变量用来装用户输入的数据
	char name[20];
	printf("请输入药品id:");
	scanf("%d", &id);
	printf("请输入药品名:");
	scanf("%s", name);
	printf("请输入药品数量:");
	scanf("%d", &number);
	printf("请输入药品价格:");
	scanf("%d", &price);
	medicine* newnode = creatnode(id, name, number, price);//创建一个新的节点
	if (head == NULL) {
		return newnode;//头节点为空就返回自己，自己作为头节点
	}
	medicine* p = head;
	while (p->next != NULL) {
		p = p->next;//不为空就一直向后寻找尾节点
	}
	p->next = newnode;//把新节点接到链表后面
	printf("录入成功！\n");
	return head;//返回头节点
}

//打印药品表单函数         OK
void print_medicine(medicine* head) {
	int n = 1;
	medicine* p = head;
	if (head == NULL) {
		printf("目前没有药品，快去添加吧！\n");
		return;
	}
	printf("%-14s%-14s%-14s%-14s%-14s\n","编号","药品id","药品名称","药品数量","药品价格");
	while (p != NULL) {//在%和转义符之间加数字代表这个字符应该有多宽，如果没有那么宽，会自动补足，超过的话也不会截断
		printf("%-14d", n);//-代表左对齐，不加则默认右对齐
		printf("%-14d", p->id);
		printf("%-14s", p->name);
		printf("%-14d", p->number);
		printf("%-14d\n", p->price);
		p = p->next;
		n++;
	}
}

//药品信息插入             OK
medicine* new_in_medicine(medicine* head) {
	int id, number, price,n=0,choose_in,flag=1;//首先定义好各个变量用来装用户输入的数据
	char name[20];
	medicine* p = head;
	printf("请输入药品id:");
	scanf("%d", &id);
	printf("请输入药品名:");
	scanf("%s", name);
	printf("请输入药品数量:");
	scanf("%d", &number);
	printf("请输入药品价格:");
	scanf("%d", &price);
	medicine* newnode = creatnode(id, name, number, price);//创建一个新的节点
	if (head == NULL) {
		printf("目前没有其他药品信息，已默认插入首位！\n");
		return newnode;//头节点为空就返回自己，自己作为头节点
	}
	while (p != NULL) {
		n++;
		p = p->next;
	}
	while (flag) {
		printf("请输入你要插入的位置：\n");
		scanf("%d", &choose_in);
		if (choose_in > 0 && choose_in <= n) {
			flag = 0;
		}
		else {
			printf("请输入1-%d之间的数字！\n", n);
		}
	}//开始按情况讨论
	p = head;//重置p指针到head
	if (choose_in == 1) {//1.插在头节点之前
		newnode->next = head;
		printf("插入成功！\n");
		return newnode;//返回自己作为头节点
	}
	else {
		choose_in-=2;//找到目标节点的前一个节点
		while (choose_in != 0) {
			p = p->next;
			choose_in--;
		}
		newnode->next = p->next;//插入
		p->next = newnode;
		printf("插入成功！\n");
		return head;
	}
}

//药品数据统计(简单统计和综合统计？)
// 简单统计函数（总数、总库存、最高单价）   OK
void simple_statistics(medicine* head) {
	if (head == NULL) {
		printf("暂无药品数据，无法统计！\n");
		return;
	}
	int total_count = 0;       // 药品种类总数
	int total_stock = 0;       // 药品总库存数量
	int max_price = 0;         // 最高单价
	char max_price_name[20];   // 最高单价药品名称
	medicine* p = head;
	while (p != NULL) {
		total_count++;		// 1. 统计药品种类数
		total_stock += p->number;		// 2. 统计总库存数量
		if (p->price > max_price) {		// 3. 找最高单价药品
			max_price = p->price;
			strcpy(max_price_name, p->name);
		}
		p = p->next;
	}
	printf("============ 统计结果 ============\n");	// 打印统计结果
	printf("1. 药品种类总数：%d 种\n", total_count);
	printf("2. 药品总库存数量：%d 件\n", total_stock);
	printf("3. 最高单价药品：%s（单价：%d 元）\n", max_price_name, max_price);
	printf("==================================\n");
}

// 综合统计函数（价格区间、库存、总价+均价）OK
void comprehensive_statistics(medicine* head) {
	if (head == NULL) {
		printf("暂无药品数据，无法统计！\n");
		return;
	}
	int low_price_count = 0;    // 低价药品（<50元）数量
	int mid_price_count = 0;    // 中价药品（50-200元）数量
	int high_price_count = 0;   // 高价药品（>200元）数量
	int stock_enough = 0;       // 库存充足（>100件）数量
	int stock_short = 0;        // 库存不足（≤100件）数量
	int total_value = 0;        // 药品总价值（单价×库存）
	float avg_price = 0.0;      // 药品平均单价
	int total_count = 0;
	medicine* p = head;
	while (p != NULL) {
		total_count++;
		if (p->price < 50) {		// 1. 按价格区间统计
			low_price_count++;
		}
		else if (p->price <= 200) {
			mid_price_count++;
		}
		else {
			high_price_count++;
		}		
		if (p->number > 100) {// 2. 按库存等级统计
			stock_enough++;
		}
		else {
			stock_short++;
		}		
		total_value += p->price * p->number;// 3. 计算总价值
		p = p->next;
	}	
	avg_price = (float)total_value / total_count;// 计算平均单价(强制转换为浮点数）
	
	printf("============ 统计结果 ============\n");// 打印统计结果
	printf("1. 价格区间统计：\n");
	printf("   - 低价药品（<50元）：%d 种\n", low_price_count);
	printf("   - 中价药品（50-200元）：%d 种\n", mid_price_count);
	printf("   - 高价药品（>200元）：%d 种\n", high_price_count);
	printf("2. 库存统计：\n");
	printf("   - 库存充足（>100件）：%d 种\n", stock_enough);
	printf("   - 库存不足（≤100件）：%d 种\n", stock_short);
	printf("3. 价值统计：\n");
	printf("   - 药品总价值：%d 元\n", total_value);
	printf("   - 药品平均单价：%.2f 元\n", avg_price);
	printf("==================================\n");
}

//药品排序函数（要有升排和降排）

//id排序                   OK
medicine* sort_medicine_id(medicine*head) {
	int choose,flag=1,l;
	medicine* cur = head;//移动节点
	medicine* tail = NULL;//尾节点
	//已经把交换函数打包了，不需要在这里再定义中间节点了
	if (head == NULL) {
		printf("没有数据，无法排序!\n");
		return NULL;
	}
	while (flag) {
		printf("请选择是升序排序或降序排序: \n");
		printf("1.升序排序   2.降序排序\n");
		scanf("%d", &choose);
		if (choose != 1 && choose != 2) {
			flag = 1;
			printf("请输入1或2，谢谢！\n");
		}
		else {
			flag = 0;
		}
	}
	l = get_list_length(head);//求链表长度
	if (l == 1) {
		printf("排序成功！\n");
		return head;
	}
	if (choose == 1) {//升序
		while (cur != tail) {
			while (cur->next != tail) {
				if (cur->id>cur->next->id) {
					swap_medicine(cur, cur->next);
				}
				cur = cur->next;
			}
			tail = cur;
			cur = head;
		}
	}
	else {//降序
		while (cur != tail) {
			while (cur->next != tail) {
				if (cur->id < cur->next->id) {
					swap_medicine(cur, cur->next);
				}
				cur = cur->next;
			}
			tail = cur;
			cur = head;
		}
	}
	printf("排序成功！\n");
	return head;
}

//价格排序                 OK
medicine* sort_medicine_price(medicine* head) {
	int choose, flag = 1, l;
	medicine* cur = head;//移动节点
	medicine* tail = NULL;//尾节点
	//已经把交换函数打包了，不需要在这里再定义中间节点了
	if (head == NULL) {
		printf("没有数据，无法排序!\n");
		return NULL;
	}
	while (flag) {
		printf("请选择是升序排序或降序排序: \n");
		printf("1.升序排序   2.降序排序\n");
		scanf("%d", &choose);
		if (choose != 1 && choose != 2) {
			flag = 1;
			printf("请输入1或2，谢谢！\n");
		}
		else {
			flag = 0;
		}
	}
	l = get_list_length(head);//求链表长度
	if (l == 1) {
		printf("排序成功！\n");
		return head;
	}
	if (choose == 1) {//升序
		while (cur != tail) {
			while (cur->next != tail) {
				if (cur->price > cur->next->price) {
					swap_medicine(cur, cur->next);
				}
				cur = cur->next;
			}
			tail = cur;
			cur = head;
		}
	}
	else {//降序
		while (cur != tail) {
			while (cur->next != tail) {
				if (cur->price < cur->next->price) {
					swap_medicine(cur, cur->next);
				}
				cur = cur->next;
			}
			tail = cur;
			cur = head;
		}
	}
	printf("排序成功！\n");
	return head;
}

//测试模块函数部分开始     

//创建新节点函数           OK
user* creatnode_user(char name[], char password[], int phone_number)
{
	user* newnode = (user*)malloc(sizeof(user));
	if (newnode == NULL) {
		printf("内存分配失败！\n");
		return;
	}
	newnode->phone_number = phone_number;
	strcpy(newnode->name, name);
	strcpy(newnode->password, password);
	newnode->next = NULL;
	return newnode;
}

//储存现有数据             OK
void save_user(user* head) {
	FILE* fp = fopen("user.txt", "wb");//以二进制只写的方法打开medicine。txt
	if (fp == NULL) {
		printf("储存文件时打开文件失败！");
		return;
	}//如果打开失败就返回并报错提醒
	user* p = head;
	while (p != NULL) {
		fwrite(p, sizeof(user), 1, fp);//向里面写数据
		p = p->next;//移动指针
	}
	fclose(fp);//关闭文件
}

//读取储存的数据           OK
user* read_user() {
	FILE* fp = fopen("user.txt", "rb");//以二进制只读的方法打开文件
	if (fp == NULL) {
		printf("读取文件时打开文件失败！");//打开失败就报错返回
		return NULL;
	}
	user* head = NULL;//准备链表头节点
	user* tail = NULL;//准备链表尾节点
	user m;//准备写入的结构体中转站
	while (fread(&m, sizeof(user), 1, fp) == 1) //fread函数的返回值是成功读取的个数，利用这个来判断是否读取完毕
	{
		user* node = creatnode_user(m.name, m.password, m.phone_number);//把从文件拿到的数据存入节点
		if (head == NULL) {
			head = node;
			tail = node;
		}
		else {
			tail->next = node;
			tail = node;
		}
	}
	fclose(fp);//关闭文件
	return head;//返回头节点的地址
}

//注册信息录入             OK
user* get_new_user(user* head) {
	int phone_number;//首先定义好各个变量用来装用户输入的数据
	char name[20],password[20];
	printf("请输入用户名:");
	scanf("%s", name);
	printf("请输入密码:");
	scanf("%s", password);
	printf("请输入手机号:");
	scanf("%d", &phone_number);
	user* newnode = creatnode_user(name,password,phone_number);//创建一个新的节点
	if (head == NULL) {
		printf("注册成功！\n");
		return newnode;//头节点为空就返回自己，自己作为头节点
	}
	user* p = head;
	while (p->next != NULL) {
		if (!strcmp(p->name, newnode->name)) {
			printf("用户名重复，请重新注册！\n");//不允许用户名重复
			return head;
		}
		p = p->next;//不为空就一直向后寻找尾节点
	}
	if (!strcmp(p->name, newnode->name)) {//最后一个节点无法被检测，所以多写一次
		printf("用户名重复，请重新注册！\n");
		return head;
	}
	p->next = newnode;//把新节点接到链表后面
	printf("录入成功！\n");
	return head;//返回头节点
}

//登录函数                 OK
user* search_user(user* head) {
	char name[20];
	int n = 0;
	user* end = NULL;
	printf("请输入用户名:\n");
	scanf("%s", name);
	if (head == NULL) {
		printf("该用户名尚未注册!\n");
		return NULL;
	}
	user* p = head;
	while (p != NULL) {
		if (!strcmp(p->name, name)) {
			end = p;
			n++;
			break;
		}
		p = p->next;
	}
	if (n == 0) {
		printf("该用户名尚未注册!\n");
		return NULL;
	}
	return end;
}

//测试模块函数部分结束

//函数模块结束
int main() {
	//参数定义区
	//定义控制循环的flag和用户选择的choose
	int flag = 1, choose,choose_search,choose_stat, choose_sort;
	medicine* zhi = NULL;//查询时使用的指针
	medicine* head = read_medicine();//头节点
	//登录注册参数定义区
	int flag_choose = 1, choose_user;
	char psw_user[20];
	user* psw = NULL;
	user* head_user = read_user();//用户信息头节点
	//登录注册区

	while (flag_choose) {
		printf("欢迎使用药品信息管理系统\n    请选择登录或注册：\n");
		printf("    1.登录    2.注册\n");
		scanf("%d", &choose_user);
		switch (choose_user)
		{
		case 1://即查找，直接复用查找代码即可
			psw = search_user(head_user);
			if (psw == NULL) {
				break;
			}
			printf("请输入密码：\n");
			scanf("%s", psw_user);
			if (!strcmp(psw_user, psw->password)) {
				printf("登录成功！\n");
				flag_choose = 0;
			}
			else {
				printf("密码错误！\n");
			}
			break;
		case 2:
			head_user = get_new_user(head_user);//输入信息
			save_user(head_user);//保存数据
			break;
		default:
			printf("请按规则输入，谢谢！\n");
			break;
		}
	}

	//管理系统主体
	//无限循环，在用户完成操作之后还可以回到界面
	while (flag) {
		printf("====================================\n");
		printf("||--------药品信息管理系统--------||\n");
		printf("||---------1.药品数据查询---------||\n");
		printf("||---------2.药品数据录入---------||\n");
		printf("||---------3.药品数据修改---------||\n");
		printf("||---------4.药品数据删除---------||\n");
		printf("||---------5.药品数据统计---------||\n");
		printf("||---------6.药品报表打印---------||\n");
		printf("||---------7.药品排序选项---------||\n");
		printf("||---------8.药品信息插入---------||\n");
		printf("||---------9.退出管理系统---------||\n");
		printf("====================================\n");
		scanf("%d", &choose);
		//用户选择执行的操作
		switch (choose)
		{
		case 1://已验证可行(重写完毕）
			//数据查询
			printf("请选择查询方式：\n");
			printf("1.id查询\n");
			printf("2.药名查询\n");
			printf("3.id+药名组合查询\n");
			scanf("%d", &choose_search);
			switch (choose_search)
			{
			case 1:
				//id查询调用
				zhi = search_medicine_id(head,0);
				break;
			case 2:
				//药名查询调用
				zhi = search_medicine_name(head,0);
				break;
			case 3:
				//组合查询调用
				zhi = search_medicine_and(head,0);
				break;
			default:
				printf("请输入1-3中间的数字，谢谢。\n");
				break;
			}
			break;
		case 2://已验证可行
			//数据录入
			head=get_new_medicine(head);
			save_medicine(head);//保存输入的数据
			break;
		case 3://已验证可行
			//数据修改
			zhi = search_medicine_id(head,1);//复用id查找的函数
			if (zhi != NULL) {//不为空指针（即找到的话）对数据进行修改
			change_medicine(zhi);
			save_medicine(head);
			}
			break;
		case 4://已验证可行
			//数据删除
			//要找到前一个指针，因此无法复用函数
			delete_medicine(&head);
			save_medicine(head);//保存
			break;
		case 5://已验证可行
			//数据统计
			printf("请选择统计类型：\n");
			printf("1. 简单统计\n");
			printf("2. 综合统计\n");
			scanf("%d", &choose_stat);
			if (choose_stat == 1) {
				simple_statistics(head);
			}
			else if (choose_stat == 2) {
				comprehensive_statistics(head);
			}
			else {
				printf("请输入1或2！\n");
			}
			break;
		case 6://已验证可行
			//数据打印
			print_medicine(head);
			break;
		case 7://已验证可行
			//数据排序
			printf("请选择排序类型：\n");
			printf("1. 根据id排序\n");
			printf("2. 根据价格排序\n");
			scanf("%d", &choose_sort);
			if (choose_sort == 1) {
				//id排序函数
				head = sort_medicine_id(head);
				save_medicine(head);
			}
			else if (choose_sort == 2) {
				//价格排序函数
				head = sort_medicine_price(head);
				save_medicine(head);
			}
			else {
				printf("请输入1或2！\n");
			}
			break;
		case 8://已验证可行
			//数据插入
			head=new_in_medicine(head);
			save_medicine(head);
			break;
		case 9://已验证可行
			//退出系统
			flag = 0;
			save_medicine(head);
			break;
		default://已验证可行
			printf("请输入规定的数字进行操作，谢谢。\n");
			break;
		}
	}
	return 0;
}