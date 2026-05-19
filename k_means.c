#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <termios.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 40
#define N_CLUSTER 5 // 0~4
#define N_ELEMENT 500
#define MAX_X 300
#define MAX_Y 300

// 11 # 01 」00 _ 
// 11   11   11

typedef struct {
    double x;
    double y;
} Point;
Point cluster_centers[N_CLUSTER];

Point arr[N_ELEMENT];
char group[N_ELEMENT] = {0};

void init_arr();

char color[8]= {2,3,4,5,6,1,7}; // 6個目はクラスタ中心 7個目は何もないとき

// 0b00000ccc cccは色 \e[3Cm Cにcccの10進数表記を入れる
char buffer[HEIGHT][WIDTH]= {{6}};
void draw()
{
    // bufferにセット
    for(int i=0; i<HEIGHT; i++){
        // リセット
        for(int j=0; j<WIDTH; j++){
            buffer[i][j] = 6;
        }
    }
    for(int i=0; i<N_ELEMENT; i++){
        //座標をターミナル用に変換
        int x = (int)(arr[i].x * (WIDTH - 1) / (double)MAX_X);
        int y = (int)(arr[i].y * (HEIGHT - 1) / (double)MAX_Y);
        if (x < 0) x = 0;
        if (y < 0) y = 0;
        if (x >= WIDTH) x = WIDTH - 1;
        if (y >= HEIGHT) y = HEIGHT - 1;
        buffer[y][x] = group[i];
    }
    // クラスター中心　上書き
    for (int i=0; i<N_CLUSTER;i++){
        int x = (int)(cluster_centers[i].x * (WIDTH - 1) / (double)MAX_X);
        int y = (int)(cluster_centers[i].y * (HEIGHT - 1) / (double)MAX_Y);
        if (x < 0) x = 0;
        if (y < 0) y = 0;
        if (x >= WIDTH) x = WIDTH - 1;
        if (y >= HEIGHT) y = HEIGHT - 1;
        buffer[y][x] = 5;
    }

    // bufferを基に描画
    //左上に移動
    printf("\e[%d;%dH",1,1);
    for(int y=0; y<HEIGHT; y++){
        for(int x=0; x<WIDTH; x++){
            printf("\e[3%dm#", color[(int)buffer[HEIGHT-1-y][x]]);
        }
        printf("\n");
    }
    

}

void allocate();
int update();

char getch(void) {
    struct termios oldt, newt;
    char ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

int main()
{
    init_arr();
    srand((unsigned int)time(NULL));
    for (int i=0; i<N_CLUSTER; i++){
        // (1 ~ 299)
        cluster_centers[i] = (Point){rand()%MAX_X, rand()%MAX_Y};
    }
    // 画面をクリアして左上へ移動
    printf("\e[2J");
    fflush(stdout);
    
    int count=0;
    int max_sikou=30;
    for(int i=0; i<max_sikou;i++){
        count++;
        allocate();
        draw();
        
        printf("\e[0m\n[Enter/Space] 次のステップへ  [q] 終了 count: %d\n",count);
        char c = getch();
        if (c == 'q') break;
        
        if(update()==1) break;
        
    }
    
    printf("\e[0m%d回 終了\n", count);


    return 0;
}

void allocate(){
    for(int i=0; i<N_ELEMENT; i++)
    {
        double min = 1e18; // unsigned int の最大値(UINT_MAX)になります
        for(int j=0; j<N_CLUSTER;j++)
        {
            double dx = arr[i].x - cluster_centers[j].x;
            double dy = arr[i].y - cluster_centers[j].y;
            double u = dx * dx + dy * dy;
            if(u < min) {min=u; group[i]=j;}

        }
    }
}
// updateした際、前回と変わらない場合は1を返す
int update(){
    Point sumoc[N_CLUSTER] = {0}; // Sum of each cluster
    int ele_n[N_CLUSTER] = {0}; // Nums of Element
    for(int i=0; i<N_ELEMENT; i++)
    {
        ele_n[group[i]] ++;
        sumoc[group[i]].x += arr[i].x;
        sumoc[group[i]].y += arr[i].y;
    }
    int p_flag=1;
    for (int i=0; i<N_CLUSTER;i++)
    {
        if(ele_n[i]==0) {
            cluster_centers[i] =(Point){rand()%299+1,rand()%299+1};
            p_flag = 0;
            continue;
        }
        Point new_point={sumoc[i].x / ele_n[i], sumoc[i].y / ele_n[i]};
        // p_flag &= ((cluster_centers[i].x == new_point.x) && (cluster_centers[i].y == new_point.y));
        p_flag &= ((fabs(cluster_centers[i].x - new_point.x) < 1e-6) && (fabs(cluster_centers[i].y - new_point.y) < 1e-6));
        cluster_centers[i] = new_point;
    }
    return p_flag;

}

void init_arr()
{
    FILE *fp = fopen("points.bin", "rb");
    if (fp == NULL) {
        printf("Error opening file points.bin\n");
        exit(EXIT_FAILURE);
    }
    
    // arrは N_ELEMENT 個の要素を読み込む
    size_t read_count = fread(arr, sizeof(Point), N_ELEMENT, fp);
    if (read_count != N_ELEMENT) {
        printf("Warning: Expected to read %d points, but read %zu\n", N_ELEMENT, read_count);
    }
    
    fclose(fp);
}
