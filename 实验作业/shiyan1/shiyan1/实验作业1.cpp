#include<graphics.h>
#include<ege.h>

int main()
{
    initgraph(1200, 900);//生成画布
    setbkcolor(WHITE);//设置背景色为白色
    setfont(30, 0, "宋体");//设置字体
    setcolor(BLACK);//设置字体颜色为黑色
    setfontbkcolor(YELLOW);//设置字体背景色为黄色
    char* sturBuff=(char*)malloc(sizeof(char)*50);//定义一个字符数组
    for (;;)
    {
        inputbox_getline("欢迎您进入画板，请根据菜单选择您想进行的操作:", "1.读取文件2.不读取文件", sturBuff, 50);//获取用户输入
        if (sturBuff != NULL) {
            if (sturBuff[0] == '1') {
                // 执行相应的操作
                outtext("无可读取的文件");
                continue;
            }
            else if (sturBuff[0] == '2')//判断用户输入是否为 2
            {
                for (;;)
                {
                    outtext("请选择您想进行的操作：");//输出提示语
                    outtext("1.绘画");//输出选项 1
                    outtext("2.退出");//输出选项 2
                    inputbox_getline("请选择您想进行的操作：", "1.绘画2.退出", sturBuff, 50);//获取用户输入

                    if (sturBuff != NULL) {
                        if (sturBuff[0] == '1')//判断用户输入是否为 1
                        {
                           
                            outtext("请选择您想进行的操作：");//输出提示语
                            outtext("1.作画");
                            outtext("2.清除画布");
                            outtext("3.退出");
                            
                            inputbox_getline("请选择您想进行的操作：", "1.作画2.清除画布3.退出", sturBuff, 50);
                            if (sturBuff[0] == '1')//判断用户输入是否为 1
                            {
                                inputbox_getline("请选择您想进行的操作：", "1.画直线 2.画矩形 3.画圆 4.鼠标绘画 5.退出", sturBuff, 50);
                                switch (sturBuff[0])
                                {
                                case '1':  line(100, 100, 200, 200);  break;//画直线
                                case '2':  setbkcolor(WHITE); setfillcolor(BLACK); bar(100, 100, 200, 200); break;//画矩形
                                case '3':  setbkcolor(WHITE); setfillcolor(BLACK); fillellipse(500, 54, 50, 50);  break;//画圆
                                case '4':   if (keystate(key_mouse_l)) {
                                    int mouse_x, mouse_y;
                                    mousepos(&mouse_x, &mouse_y);
                                    linerel(mouse_x, mouse_y);
                                }
                                    break;
                                
                                        
                                       
                                case '5':  closegraph(); break;//退出
                                default: outtext("输入错误"); break;//输入错误
                                }
                                
                            }
                            else if (sturBuff[0] == '2')//判断用户输入是否为 2
                            {
                                cleardevice();//清除画布
                            }
                            continue;
                        }
                        else if (sturBuff[0] == '2') {
                            closegraph(); break;
                        }
                    }
                }
                break;
            }
        }
    }
    getch();//等待用户按下任意键

    free(sturBuff);
    return 0;
}
