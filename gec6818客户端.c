#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h> /* superset of previous */
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include "font.h"
#include <linux/input.h>
#include <sys/mman.h>

char buf_file[10]="start_file";
char buf_text[10]="start_text";
char top_to_ser[1024] = {0};


void show_color_all(int *lcd,int color)  //刷新全部lcd
{
    for(int y = 0 ; y<480;y++)
        for(int x= 0;x<800;x++)
        {
            *(lcd+y*800+x) = color;
        }
}
void show_color_top(int *lcd,int color)  //刷新全部lcd
{
    for(int y = 0 ; y<100;y++)
        for(int x= 0;x<800;x++)
        {
            *(lcd+y*800+x) = color;
        }
}
void show_color_mid(int *lcd,int color)  //刷新全部lcd
{
    for(int y = 100 ; y<380;y++)
        for(int x= 0;x<800;x++)
        {
            *(lcd+y*800+x) = color;
        }
}
void show_color_under(int *lcd,int color)  //刷新全部lcd
{
    for(int y = 380 ; y<480;y++)
        for(int x= 0;x<800;x++)
        {
            *(lcd+y*800+x) = color;
        }
}

void lcd_show_top(char *show_buf)
{
    int fd = open("/dev/fb0",O_RDWR);
    int color [800*480] = {0};
    if(fd<0)
    {
        printf("打开失败\n");
    }
    else
    {
        printf("打开成功");
    }
    void *p = mmap(NULL, 800 * 480 * 4, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0); 
    if (p == MAP_FAILED) 
    { 
        printf("映射失败\n"); 
    } 
    else 
    { 
        printf("映射成功\n"); 
    }
    show_color_top(p,0xffffff);
    font *f = fontLoad("/usr/share/fonts/DroidSansFallback.ttf"); 
    if (f == NULL) 
    { 
        printf("加载字库失败\n"); 
    }
    fontSetSize(f,32);
    bitmap *bm = createBitmapWithInit(800, 100,4,getColor(255,255,255,255)); 
    fontPrint(f, bm, 20, 0,show_buf, getColor(0,0,0,0), 800); 
    show_font_to_lcd(p, 0, 0, bm);

    destroyBitmap(bm);
}
void lcd_show_mid(char *show_buf)
{
    int fd = open("/dev/fb0",O_RDWR);
    int color [800*480] = {0};
    if(fd<0)
    {
        printf("打开失败\n");
    }
    else
    {
        printf("打开成功");
    }
    void *p = mmap(NULL, 800 * 480 * 4, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0); 
    if (p == MAP_FAILED) 
    { 
        printf("映射失败\n"); 
    } 
    else 
    { 
        printf("映射成功\n"); 
    }
    show_color_mid(p,0xffffff);
    font *f = fontLoad("/usr/share/fonts/DroidSansFallback.ttf"); 
    if (f == NULL) 
    { 
        printf("加载字库失败\n"); 
    }
    fontSetSize(f,32);
    bitmap *bm = createBitmapWithInit(800, 280,4,getColor(0, 255, 255, 255)); 
    fontPrint(f, bm, 20, 0,show_buf, getColor(0,0,0,0), 800); 
    show_font_to_lcd(p, 0, 100, bm);

    destroyBitmap(bm);
}

//第一幅图像
void lcd_show_under() 
{
    int fd = open("/dev/fb0", O_RDWR);
    if (fd < 0) {
        printf("打开失败\n");
        // 可以选择继续执行，也可以直接退出程序
    } 
    void *lcd = mmap(NULL, 800 * 480 * 4, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (lcd == MAP_FAILED) {
        printf("映射失败\n");
        // 可以选择继续执行，也可以直接退出程序
    } else {
    
        printf("请点击按钮：语音输入  语义理解  历史记录\n");
    }
    show_color_all(lcd,0xffffff);

    font *f = fontLoad("/usr/share/fonts/DroidSansFallback.ttf");
    if (f == NULL) {
        printf("加载字体失败\n");
        // 可以选择继续执行，也可以直接退出程序
    }

    fontSetSize(f, 48);

    // 显示框"语言输入"
    bitmap *bm1 = createBitmapWithInit(260, 100, 4, getColor(0, 205, 255, 240));
    fontPrint(f, bm1, 38, 28, "语音输入", getColor(0, 0, 0, 0), 0);
    show_font_to_lcd(lcd, 0, 380, bm1);
    destroyBitmap(bm1);

    // 显示框"语义理解"
    bitmap *bm2 = createBitmapWithInit(260, 100, 4, getColor(0, 205, 255, 240));
    fontPrint(f, bm2, 38, 28, "语义理解", getColor(0, 0, 0, 0), 0);
    show_font_to_lcd(lcd, 260, 380, bm2);
    destroyBitmap(bm2);

    // 显示框"历史记录"
    bitmap *bm3 = createBitmapWithInit(280, 100, 4, getColor(0, 205, 255, 240));
    fontPrint(f, bm3, 38, 28, "历史记录", getColor(0, 0, 0, 0), 0);
    show_font_to_lcd(lcd, 520, 380, bm3);
    destroyBitmap(bm3);

    // 关闭文件描述符
    close(fd);
}

void lcd_show1(char *show_buf) //历史记录界面
{
    int fd = open("/dev/fb0", O_RDWR);
    if (fd < 0) {
        printf("打开失败\n");
        // 可以选择继续执行，也可以直接退出程序
    } 

    void *lcd = mmap(NULL, 800 * 480 * 4, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (lcd == MAP_FAILED) {
        printf("映射失败\n");
        // 可以选择继续执行，也可以直接退出程序
    } 
    show_color_all(lcd,0xffffff);
    font *f = fontLoad("/usr/share/fonts/DroidSansFallback.ttf");
    if (f == NULL) {
        printf("加载字体失败\n");
        // 可以选择继续执行，也可以直接退出程序
    }
    fontSetSize(f, 64);
    // 显示框"返回"
    bitmap *bm11 = createBitmapWithInit(250, 100, 4, getColor(0, 205, 201, 201));
    fontPrint(f, bm11, 30, 20, "返回", getColor(0, 0, 0, 0), 0);
    show_font_to_lcd(lcd, 15, 380, bm11);
    destroyBitmap(bm11);
    // 关闭文件描述符
    close(fd);
}

// 获取触摸屏坐标
int get_touch(int *x, int *y)
{
    // 1.打开触摸屏驱动设备文件
    int fd = open("/dev/input/event0", O_RDWR);
    if (fd < 0)
    {
        printf("打开触摸屏设备失败\n");
        return -1;
    }
    // 2.不断读取触摸屏设备的输入信息到模型中
    while (1)
    {
        struct input_event ev;
        read(fd, &ev, sizeof(ev));
    // 3.处理输入模型数据，获取坐标
        if (ev.type == EV_ABS && ev.code == ABS_X)
        {
            *x = ev.value * 800 / 1024;
        }
        if (ev.type == EV_ABS && ev.code == ABS_Y)
        {
        *y = ev.value* 480 / 600;
        }   
        if (*x != 0 && *y != 0)
        {
            break;
        }
    }
    printf("x=%d, y=%d\n", *x, *y);
    close(fd);
}




/// @brief 客户端发送文件函数
/// @param path 
/// @param tcp_socket 
/// @return 
int client_sendfile(char *path, int tcp_socket)
{
	// 获取文件的大小
	int fd = open(path, O_RDWR);
	if (fd == -1)
	{
		printf("打开文件失败\n");
		return -1;
	}
	// 获取文件的大小函数
	long file_size = lseek(fd, 0, SEEK_END);
	lseek(fd, 0, SEEK_SET);
	printf("当前文件大小:%ld\n", file_size);

	// 发送文件大小给服务器
	char file_size_str[100];
	sprintf(file_size_str, "%ld", file_size);
	write(tcp_socket, file_size_str, strlen(file_size_str));

	// 等待服务器应答
	char buffer[100] = {0};
	read(tcp_socket, buffer, sizeof(buffer));
	printf("%s\n", buffer);
	if (strcmp(buffer, "ok") == 0)
	{
		printf("服务器接收文件大小成功\n");
	}
	else
	{
		printf("服务器拒绝接收\n");
		close(fd);
		return -1;
	}

	// 循环发送文件的数据给服务器
	while (1)
	{
		char buffer[4096] = {0};
		int len = read(fd, buffer, sizeof(buffer)); // 读取本地文件的数据
		if (len <= 0)
		{
			printf("发送完毕\n");
			break;
		}

		write(tcp_socket, buffer, len); // 把读取到的本地数据，发送到网络中
	}

	// 等待服务器接收完毕
	read(tcp_socket, buffer, sizeof(buffer));
	if (strcmp(buffer, "end") == 0)
	{
		printf("服务器接收完毕\n");
	}
	else
	{
		printf("服务器接收失败\n");
	}
	close(fd);
	return 0;
}

/// @brief 客户端接收文本函数
/// @param tcp_socket 
/// @param dest 
void client_recv_text(int tcp_socket,char *dest)
{
	static char recv_text[4096] = {0};		// 保存接收到的文本
	memset(recv_text, 0, sizeof(recv_text));
	read(tcp_socket, recv_text,  sizeof(recv_text));		// 从网络中读取接收的内容
    strncpy(dest,recv_text, strlen(recv_text));
}


/// @brief 客户端发送文本函数
/// @param tcp_socket  
//直接使用write

// 获取语音文件的文本内容
// name :需要获取语义的语音文件
// text :获取到的文本内容
int Get_Speech_top(char *name,int tcp_socket,char *text )
{
    // 1.打开文件
    int fd = open(name, O_RDWR);
    if (fd < 0)
    {
        printf("打开文件失败\n");
        return -1;
    }
    while (1)
    {
        // 2.读取文件的内容
        char buf[4096] = {0};
        int size = read(fd, buf, 4096);
        if (size <= 0)
        {
            printf("文件读取成功....\n");
            break;
        }
        // 3.发送到网络中
        int sen_size = write(tcp_socket, buf, size);
        if(sen_size <0)
        {
            printf("发送文件数据失败\n"); 
        }
        else        //文件读取成功再等待
        {
            printf("发送文件数据位数为:%d\n",sen_size); 
        }
    }
    char msg[1024] = {0};// 读取服务器返回的语义
    read(tcp_socket, msg, 1024); //读取不做检测直接接收
    strcpy(text, msg);// 保存语义

    close(fd);
}

int Get_Speech_glm(char *top,int tcp_socket,char *text)
{
    int siez_at= write(tcp_socket,buf_text,strlen(buf_text));//发送指令
    printf("发送指令成功位数为:%d",siez_at);
    int send_size = write(tcp_socket,top,strlen(top)); // 发送到网络中
    if(send_size <=0)
    {
        printf("发送问题失败\n");
        return -1;
    }
    else
    {
        printf("发送问题成功,位数为:%d\n",send_size);
    }
    // 读取服务器返回的语义
    char msg[4096] = {0};
    read(tcp_socket, msg, sizeof(msg));//不做检测直接读取语义解释
    // 保存语义
    strcpy(text, msg);
}

int main()
{
    // 1.创建客户端通信对象
    int tcp_socket = socket(AF_INET, SOCK_STREAM, 0);

    // 2.链接服务器
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;    // IPV4
    server_addr.sin_port = htons(1414); // 设置端口
    server_addr.sin_addr.s_addr = inet_addr("192.168.46.39");
    if (connect(tcp_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        printf("连接失败\n");
        return -1;
    }
    printf("连接服务端成功\n");
    lcd_show_under();
    char sceen_flag =1;
    while (1)
    {
        int x= 0;
        int y= 0;
        get_touch(&x,&y);
        if(sceen_flag==1)
        {
            if(x>15&&x<200&&y>380&&y<480)
            {
                char top[1024] = {0};
                printf("正在录音......\n");
                system("arecord  -d  3 -r 16000 -c 1 -f S16_LE -t  wav test.wav");
                printf("录制完毕\n");
                int siez_at = write(tcp_socket,buf_file,strlen(buf_file)); //发送指令
                printf("发送指令成功位数为:%d",siez_at);
                //Get_Speech_top("test.wav",tcp_socket,top); // 获取音频文件的语义
                client_sendfile("test.wav",tcp_socket);
                client_recv_text(tcp_socket,top);
                strcpy(top_to_ser,top);
                printf("top:%s\n", top);
                lcd_show_top(top);
            }
            else if(x>275&&x<420&&y>380&&y<480)
            {
                char buffer_mid[4096] = {0};
                Get_Speech_glm(top_to_ser,tcp_socket,buffer_mid);
                printf("结果:%s\n", buffer_mid);
                lcd_show_mid(buffer_mid);
            }   
            if(x>=535&&x<=785&&y>=380&&y<480)
            {
                sceen_flag = 2;
                lcd_show1(NULL);
            }
        }
        else if(sceen_flag == 2)
        {
            printf("来到第二界面\n");
            if (x >= 15 && x <= 265 && y >= 380 && y < 480) 
            {
                printf("Returning to main interface\n");
                sceen_flag = 1;
                lcd_show_under();
            }
        }
    }
    close(tcp_socket);
}