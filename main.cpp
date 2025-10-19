#include <csignal>
#include <iostream>
#include <unistd.h>
void signal_func(int sig){
    switch (sig)
    {
    case SIGALRM:
        printf("tid %d pid %d\n",gettid(),getpid());//如果是因为触发了定时器而调用这个函数，就输出tid和pid
        alarm(2);//从新设置定时器，让他两秒后继续调用signal_func函数
        break;
    case SIGINT:
        printf("\nCtrl + C press...\n");//如果是触发了ctrl+c而调用这个函数，就输入对应提示信息
        exit(0);
        break;
    }
}
void test(){
    printf("-----tid %d pid %d\n",gettid(),getpid());
    signal(SIGALRM,signal_func);
    signal(SIGINT,signal_func);
    //注册信号处理函数，SIGALRM定时器信号，当alarm定时时间到时触发(调用signal_func函数并且参数传入SIGALRM)
    //SIGINT键盘中断信号，当用户按下ctrl+c时触发(调用signal_func函数并且参数传入SIGINT)
    alarm(1);//1秒后内核向当前进程发送一个SIGALARM信号


    while (true){
        std::cout<<sleep(300)<<std::endl;
    }
    // while (1);
    //这里讲一下两个while，首先必须得有一行while循环在这里卡住，不让主进程结束，不然无法实现alarm触发(进程都结束了...)
    //第一个while循环完全优于第二个while循环
    //while(true)sleep(1);cpu占用≈0%,主动睡眠让出CPU，信号相应：正常响应
    //while(1);cpu占用≈100%,忙等，不让出cpu，信号响应：能响应，但浪费资源

    // int s_time = sleep(300);
    // std::cout<<s_time<<std::endl;
    //sleep()函数，如果在睡眠期间收到信号，并且信号处理函数执行完返回，则sleep会被中断提前返回，返回值就是：还剩多少秒没睡完
    //所以在这个函数里面while(true)sleep(1);和while(true)sleep(300);没区别
}
int main(){
    test();
    return 0;
}