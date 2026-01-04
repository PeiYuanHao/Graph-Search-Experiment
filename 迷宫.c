#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 52  // 使用宏定义，而不是const int

int dx[] = {0, 1, 0, -1};  // 四个方向的x偏移量：右、下、左、上
int dy[] = {1, 0, -1, 0};  // 四个方向的y偏移量：右、下、左、上
int maze[N][N];            // 迷宫数组，0表示通路，1表示墙
bool visited[N][N];        // 访问标记数组，记录哪些位置已经访问过
int parent[N][N][2];       // 父节点数组，用于记录路径，parent[x][y][0]是x坐标，parent[x][y][1]是y坐标

typedef struct
{
    int x;
    int y;
} Point;  // 坐标点结构体

typedef struct
{
    Point *base;    // 队列存储空间的指针
    int front;      // 队头指针
    int rear;       // 队尾指针
    int maxSize;    // 队列最大容量
} Queue;  // 队列结构体

// 初始化队列
int InitQueue(Queue *q)
{
    q->base = (Point *)malloc(N * N * sizeof(Point));  // 分配存储空间
    if (!q->base)
    {
        return false;  // 分配失败
    }
    q->front = q->rear = 0;  // 初始化队头队尾指针为0
    q->maxSize = N * N;      // 设置最大容量
    return true;
}

// 入队操作
int EnQueue(Queue *q, Point e)
{
    if (q->rear == q->maxSize)  // 队列满了
    {
        printf("队列已满\n");
        return false;
    }
    q->base[q->rear] = e;  // 将元素放到队尾
    q->rear++;             // 队尾指针后移
    return true;
}

// 出队操作
int DeQueue(Queue *q, Point *e)
{
    if (q->front == q->rear)  // 队列空了
    {
        printf("队列已空\n");
        return false;
    }
    *e = q->base[q->front];  // 取出队头元素
    q->front++;              // 队头指针后移
    return true;
}

// 判断队列是否为空
bool QueueEmpty(Queue *q)
{
    return q->front == q->rear;  // 队头指针等于队尾指针时队列为空
}

// 打印路径的函数（递归实现）
void printPath(int startx, int starty, int endx, int endy)
{
    // 如果到达起点，打印起点坐标并返回
    if (endx == startx && endy == starty)
    {
        printf("(%d,%d) ", startx, starty);
        return;
    }
    
    // 递归打印从起点到当前节点的父节点的路径
    printPath(startx, starty, parent[endx][endy][0], parent[endx][endy][1]);
    // 打印当前节点坐标
    printf("(%d,%d) ", endx, endy);
}

// 广度优先搜索函数
void bfs(int m, int n)
{
    Queue q;  // 创建队列
    if (!InitQueue(&q))  // 初始化队列
    {
        printf("队列初始化失败\n");
        return;
    }
    
    // 设置入口为(1,1)，不需要定义终点变量（在函数中直接使用m,n）
    Point start = {1, 1};
    
    // 标记起点已访问，并将起点加入队列
    visited[1][1] = true;
    EnQueue(&q, start);
    
    bool found = false;  // 标记是否找到路径
    
    // 当队列不空且还没有找到路径时继续搜索
    while (!QueueEmpty(&q) && !found)
    {
        Point current;  // 当前处理的节点
        DeQueue(&q, &current);  // 从队列取出一个节点
        
        // 检查是否到达终点(m,n)
        if (current.x == m && current.y == n)
        {
            found = true;  // 找到路径，退出循环
            break;
        }
        
        // 向四个方向探索（右、下、左、上）
        for (int i = 0; i < 4; i ++ )
        {
            int nx = current.x + dx[i];  // 新的x坐标
            int ny = current.y + dy[i];  // 新的y坐标
            
            // 检查新位置是否合法：在边界内、未访问过、是通路
            if (nx >= 1 && nx <= m && ny >= 1 && ny <= n && !visited[nx][ny] && maze[nx][ny] == 0)
            {
                visited[nx][ny] = true;                // 标记为已访问
                parent[nx][ny][0] = current.x;         // 记录父节点x坐标
                parent[nx][ny][1] = current.y;         // 记录父节点y坐标
                EnQueue(&q, (Point){nx, ny});          // 将新位置加入队列
            }
        }
    }
    
    if (found)  // 如果找到了路径
    {
        printf("找到最短路径:\n");
        printPath(1, 1, m, n);  // 打印从起点到终点的路径
        printf("\n");
    }
    else  // 如果没有找到路径
    {
        printf("无法找到路径\n");
    }
    
    free(q.base);  // 释放队列占用的内存
}

int main()
{
    int m, n;  // m是行数，n是列数
    scanf("%d%d", &m, &n);  // 输入迷宫的行数和列数
    
    // 读取迷宫，注意索引从1开始使用（题目要求入口在(1,1)，出口在(m,n)）
    for (int i = 1; i <= m; i ++ )
    {
        for (int j = 1; j <= n; j ++ )
        {
            scanf("%d", &maze[i][j]);  // 读取每个位置的状态（0通路，1墙）
        }
    }
    
    // 设置边界为墙，这样就不需要额外判断边界条件
    for (int i = 0; i <= m + 1; i ++ )
    {
        maze[i][0] = 1;      // 左边界
        maze[i][n + 1] = 1;  // 右边界
    }
    for (int j = 0; j <= n + 1; j ++ )
    {
        maze[0][j] = 1;      // 上边界
        maze[m + 1][j] = 1;  // 下边界
    }
    
    // 初始化访问标记数组
    for (int i = 0; i < N; i ++ )
    {
        for (int j = 0; j < N; j ++ )
        {
            visited[i][j] = false;
        }
    }
    
    bfs(m, n);  // 执行BFS搜索

    return 0;
}
/*
10 8
0 0 0 0 1 0 0 0
1 1 0 0 1 0 1 0
0 0 0 1 0 0 0 0
0 0 0 0 1 0 1 0
1 0 1 0 0 0 0 0
0 0 1 1 1 0 1 1
1 0 0 0 1 0 0 0
0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0
*/