/*
 * 语音听写(iFly Auto Transform)技术能够实时地将语音转换成对应的文字。
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h> /* superset of previous */
#include <arpa/inet.h>

#include <fcntl.h>

#include "msp_cmn.h"
#include "msp_errors.h"
#include "qisr.h"

#define BUFFER_SIZE 4096
#define FRAME_LEN 640
#define HINTS_SIZE 100

char *file_path = "/mnt/c/mycode/project5/linux讯飞语音识别/bin/wav/test.wav";
int new_socket_text = 0; // 全局变量，所有函数都可以使用
int new_socket_glm4 = 0;
char *clear_p_s = NULL;
  //glm数据的起始指针
    char *clear_p_e = NULL;

// 接收文本都用read，读取文本都用write

/// @brief
/// @param path 文件路径
/// @param new_socket 传输new_socket
/// @return int 成功0， 失败-1
int server_recvfile(char *path, int new_socket)
{
        // 接收文件大小
    char file_size[50] = {0};
        read(new_socket, file_size, sizeof(file_size));
        // 把字符串转换为整形
    int size = atoi(file_size);
        printf("接收文件的大小为：%d\n", size);
        // 应答客户端
    write(new_socket, "ok", 2);
        // 发送ok数据给客户端
    // 创建一个新文件
    int fd = open(path, O_CREAT | O_RDWR | O_TRUNC, 0777);
        if (fd < 0)
   
    {
                printf("创建文件失败\n");
                return -1;
           
    }

        // 开始循环接收文件
    int recv_size = 0;
        while (1)
   
    {
                // 读取网络数据
        char buffer[4096] = {0};
                int ret = read(new_socket, buffer, sizeof(buffer));
                // 统计下载的大小
        recv_size += ret;
                // 写入文件
        write(fd, buffer, ret);
                // 判断下载大小与文件大小
        if (recv_size == size)
       
        {
                        printf("文件下载完成\n");
                        // 关闭文件
            close(fd);
                        break;
                   
        }
           
    }
        // 服务器通知客户端接收完毕
    write(new_socket, "end", 3);
        return 0;
}

void use_chatglm4(char *cmd)
{
        FILE *fp = popen(cmd, "r");
        if (fp == NULL)
   
    {
                printf("加载失败");
              
   
    }
        char buf[4096] = {0};
        while (1)
   
    {
                char *get = fgets(buf, sizeof(buf), fp);
                if (get == NULL)
       
        {
                        printf("加载完毕\n");
                        break;
                   
        }
           
    }
        printf("--------------以下是介绍--------------\n");
        clear_p_s = strstr(buf, "content=");
        clear_p_e = strstr(buf, "role=");
        *(clear_p_e - 2) = '\0';
        printf("%s\n", clear_p_s + 8);
        pclose(fp);
}

// 识别音频文件
void run_iat(const char *audio_file, const char *session_begin_params, char *text)
{
        const char *session_id = NULL;
        char rec_result[BUFFER_SIZE] = {0};
        char hints[HINTS_SIZE] = {0}; // hints为结束本次会话的原因描述，由用户自定义
        unsigned int total_len = 0;
        int aud_stat = MSP_AUDIO_SAMPLE_CONTINUE; // 音频状态
        int ep_stat = MSP_EP_LOOKING_FOR_SPEECH;
      // 端点检测
    int rec_stat = MSP_REC_STATUS_SUCCESS;
        // 识别状态
    int errcode = MSP_SUCCESS;

        FILE *f_pcm = NULL;
        char *p_pcm = NULL;
        long pcm_count = 0;
        long pcm_size = 0;
        long read_size = 0;

        if (NULL == audio_file)
        goto iat_exit;

        f_pcm = fopen(audio_file, "rb");
        if (NULL == f_pcm)
   
    {
                printf("\nopen [%s] failed! \n", audio_file);
                goto iat_exit;
           
    }

        fseek(f_pcm, 0, SEEK_END);
        pcm_size = ftell(f_pcm); // 获取音频文件大小
        fseek(f_pcm, 0, SEEK_SET);

        p_pcm = (char *)malloc(pcm_size);
        if (NULL == p_pcm)
   
    {
                printf("\nout of memory! \n");
                goto iat_exit;
           
    }

        read_size = fread((void *)p_pcm, 1, pcm_size, f_pcm); // 读取音频文件内容
        if (read_size != pcm_size)
   
    {
                printf("\nread [%s] error!\n", audio_file);
                goto iat_exit;
           
    }

        printf("\n开始语音听写 ...\n");
        session_id = QISRSessionBegin(NULL, session_begin_params, &errcode); // 听写不需要语法，第一个参数为NULL
        if (MSP_SUCCESS != errcode)
   
    {
                printf("\nQISRSessionBegin failed! error code:%d\n", errcode);
                goto iat_exit;
           
    }
        while (1)
   
    {
                unsigned int len = 10 * FRAME_LEN; // 每次写入200ms音频(16k，16bit)：1帧音频20ms，10帧=200ms。16k采样率的16位音频，一帧的大小为640Byte
                int ret = 0;

                if (pcm_size < 2 * len)
            len = pcm_size;
                if (len <= 0)
            break;

                aud_stat = MSP_AUDIO_SAMPLE_CONTINUE;
                if (0 == pcm_count)
            aud_stat = MSP_AUDIO_SAMPLE_FIRST;

                printf(">");
                ret = QISRAudioWrite(session_id, (const void *)&p_pcm[pcm_count], len, aud_stat, &ep_stat, &rec_stat);
                if (MSP_SUCCESS != ret)
       
        {
                        printf("\nQISRAudioWrite failed! error code:%d\n", ret);
                        goto iat_exit;
                   
        }
                pcm_count += (long)len;
                pcm_size -= (long)len;
                if (MSP_REC_STATUS_SUCCESS == rec_stat) // 已经有部分听写结果
       
        {
                        const char *rslt = QISRGetResult(session_id, &rec_stat, 0, &errcode);
                        if (MSP_SUCCESS != errcode)
           
            {
                                printf("\nQISRGetResult failed! error code: %d\n", errcode);
                                goto iat_exit;
                           
            }
                        if (NULL != rslt)
           
            {
                                unsigned int rslt_len = strlen(rslt);
                                total_len += rslt_len;
                                if (total_len >= BUFFER_SIZE)
               
                {
                                        printf("\nno enough buffer for rec_result !\n");
                                        goto iat_exit;
                                   
                }
                                strncat(rec_result, rslt, rslt_len);
                           
            }
                   
        }

                if (MSP_EP_AFTER_SPEECH == ep_stat)
            break;
                usleep(200 * 1000); // 模拟人说话时间间隙。200ms对应10帧的音频
           
    }
        errcode = QISRAudioWrite(session_id, NULL, 0, MSP_AUDIO_SAMPLE_LAST, &ep_stat, &rec_stat);
        if (MSP_SUCCESS != errcode)
   
    {
                printf("\nQISRAudioWrite failed! error code:%d \n", errcode);
                goto iat_exit;
           
    }

        while (MSP_REC_STATUS_COMPLETE != rec_stat)
   
    {
                const char *rslt = QISRGetResult(session_id, &rec_stat, 0, &errcode);
                if (MSP_SUCCESS != errcode)
       
        {
                        printf("\nQISRGetResult failed, error code: %d\n", errcode);
                        goto iat_exit;
                   
        }
                if (NULL != rslt)
       
        {
                        unsigned int rslt_len = strlen(rslt);
                        total_len += rslt_len;
                        if (total_len >= BUFFER_SIZE)
           
            {
                                printf("\nno enough buffer for rec_result !\n");
                                goto iat_exit;
                           
            }
                        strncat(rec_result, rslt, rslt_len);
                   
        }
                usleep(150 * 1000); // 防止频繁占用CPU
           
    }
        printf("\n语音听写结束\n");
        strcpy(text, rec_result); // 保存识别结果

iat_exit:
        if (NULL != f_pcm)
   
    {
                fclose(f_pcm);
                f_pcm = NULL;
           
    }
        if (NULL != p_pcm)
   
    {
                free(p_pcm);
                p_pcm = NULL;
           
    }

        QISRSessionEnd(session_id, hints);
}

// 通过服务器socket 获取客户端发送的音频文件
char *Get_Network_File(int new_socket_text)
{
        //  1.打开文件
    int fd = open(file_path, O_RDWR | O_CREAT | O_TRUNC, 0777);
        if (fd < 0)
   
    {
                printf("创建文件失败\n");
                return NULL;
           
    }
        else    
    {
                printf("文件打开成功\n");
           
    }
            // 2.读取文件的内容
            //  char buf[4096] = {0};
        //  int size = read(new_socket_text, buf, 4096);
           // 3.发送到网络中
            //  write(fd, buf, size);
        //  printf("写入数据进入文件成功\n");
    // 不断接收客户端的发送的内容
    int down_size = 0;
        while (1) // 不断读取客户端发送过来的数据
   
    {
                // 2.读取文件的内容
        char buf[4096] = {0};
                int size = read(new_socket_text, buf, 4096);
                // 3.发送到网络中
        write(fd, buf, size);

                down_size += size; // 记录当前接收的总大小
                if (down_size >= 96888)
       
        {
                        printf("接收完毕开始识别.....\n");
                        close(fd);
                        break;
                   
        }
           
    }
      
    // 返回识别的文件名
    return "wav/test.wav";
}

int main(int argc, char *argv[])
{
        int ret = MSP_SUCCESS;
        const char *login_params = "appid = c3a07dc7, work_dir = ."; // 登录参数，appid与msc库绑定,请勿随意改动

                                               /*
                                                * sub:             请求业务类型
                                                * domain:          领域
                                                * language:            语言
                                                * accent:          方言
                                                * sample_rate:     音频采样率
                                                * result_type:     识别结果格式
                                                * result_encoding: 结果编码格式
                                                *
                                                */
    const char *session_begin_params = "sub = iat, domain = iat, language = zh_cn, accent = mandarin, sample_rate = 16000, result_type = plain, result_encoding = utf8";
        /* 用户登录 */
    ret = MSPLogin(NULL, NULL, login_params); // 第一个参数是用户名，第二个参数是密码，均传NULL即可，第三个参数是登录参数
        if (MSP_SUCCESS != ret)
   
    {
                printf("MSPLogin failed , Error code %d.\n", ret);
                goto exit; // 登录失败，退出登录
           
    }
        //创建一个tcp服务器
    int tcp_socket = socket(AF_INET, SOCK_STREAM, 0);
        if (tcp_socket < 0)
   
    {
                printf("创建socket失败\n");
                return 0;
           
    }
        else    
    {
                printf("创建socket成功\n");
           
    }
        // 2.设置服务器地址信息
    struct sockaddr_in addr;
        addr.sin_family = AF_INET;
        addr.sin_port = htons(1414);
        addr.sin_addr.s_addr = inet_addr("192.168.46.39");
        // 3.绑定服务器地址信息
    if (bind(tcp_socket, (struct sockaddr *)&addr, sizeof(addr)) < 0)
   
    {
                printf("绑定失败\n");
                return -1;
           
    }
        else    
    {
                printf("绑定成功\n");
           
    }

        if (listen(tcp_socket, 5) < 0)
   
    {
                printf("监听失败\n");
                return -1;
           
    }
        else    
    {
                printf("监听成功\n");
           
    }
        // 接收客户端的链接请求
    new_socket_text = accept(tcp_socket, NULL, NULL);
        if (new_socket_text <= 0)
   
    {
                printf("客户端链接失败\n");
           
    }
        else printf("客户端连接成功\n");
        printf("等待客户端发送数据.....\n");
        char at_cmd[20] = {0};
        while (1)
   
    {
                int at_size = read(new_socket_text, at_cmd, sizeof(at_cmd));
                if (at_size <= 0) printf("获取指令失败,位数是:%d\n", at_size);
                else printf("指令是:%s位数是:%d\n", at_cmd, at_size);
                if (!strcmp(at_cmd, "start_file"))
       
        {
                        printf("指令是:%s\n", at_cmd);
                        char text[1024] = {0};
                        // 获取网络识别文件
            server_recvfile(file_path, new_socket_text);
                        run_iat("wav/test.wav", session_begin_params, text); // 识别音频函数
                        int send_size = write(new_socket_text, text, strlen(text));
                        if (send_size < 0)
           
            {
                                printf("问题发送失败\n");
                           
            }
                        else            
            {
                                printf("识别的到语音文字是:%s,发送的位数是%d\n", text, send_size);
                           
            }
                   
        }
                else if (!strcmp(at_cmd, "start_text"))
       
        {
                        printf("指令是:%s\n", at_cmd);
                        char linshi[1024] = {0};
                        int ret_size = read(new_socket_text, linshi, sizeof(linshi));
                        if (ret_size <= 0)
           
            {
                                printf("没有接收到,等待接收中......\n");
                                printf("ret_size为:%d\n", ret_size);
                           
            }
                        else            
            {
                                char cmd[2048] = {0};
                                printf("接收到的位数:%d\n", ret_size);
                                sprintf(cmd, "python3 /mnt/c/mycode/project5/use_glm4.py %s", linshi);
                                use_chatglm4(cmd);
                                printf("成功得到glm4数据\n");
                                // 把识别后的内容发生给客户端
                write(new_socket_text, clear_p_s + 8, strlen(clear_p_s + 8));
                           
            }
                   
        }
           
    }
        close(new_socket_text);

exit:
        MSPLogout(); // 退出登录

        return 0;
}