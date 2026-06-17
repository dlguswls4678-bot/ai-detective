#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

#define NUM_CRIMINALS 50
#define NUM_CLUES 10
#define IS_LEAF(node) ((node)->left == NULL && (node)->right == NULL)

const char* LAST_NAMES[] = {
    "김", "이", "박", "최", "정", "강", "조", "윤", "장", "임",
    "한", "오", "서", "신", "권", "황", "안", "송", "류", "홍"
};
const char* FIRST_MID[] = {
    "민", "준", "서", "지", "수", "현", "승", "태", "재", "경",
    "도", "진", "영", "성", "찬", "우", "혁", "나", "희", "연"
};
const char* FIRST_END[] = {
    "준", "혁", "호", "원", "석", "철", "민", "진", "윤", "훈",
    "아", "연", "희", "진", "은", "율", "빈", "영", "나", "린"
};  
#define LAST_COUNT  20
#define FIRST_COUNT 20

const char* CLUE_QUESTIONS[NUM_CLUES] = {
    "용의자가 남성입니까?",
    "용의자가 안경을 착용했습니까?",
    "용의자의 키가 175cm 이상입니까?",
    "용의자의 체형이 통통한 편입니까?",
    "용의자의 혈액형이 Rh+ 입니까?",
    "범행에 사용된 도구가 둔기류입니까?",
    "현장에서 발견된 흔적이 머리카락입니까?",
    "용의자에게 확실한 알리바이가 없습니까?",
    "용의자의 나이대가 30대 이하입니까?",
    "용의자가 평소에 담배를 피우는 흡연자입니까?"
};

typedef struct {
    char name[50];
    char realname[30];
    int  age;
    int  profile[NUM_CLUES];
} CriminalRaw;

typedef struct TreeNode {
    int clue_index;
    char data[512];
    struct TreeNode* left;
    struct TreeNode* right;
} TreeNode;

TreeNode* createNode(int clue_index, const char* data);
void      askQuestion(TreeNode* node);
int       inputAnswer();
TreeNode* classifyCriminal(TreeNode* node, int answer);
void      printResult(TreeNode* node);
void      freeTree(TreeNode* node);
TreeNode* buildDecisionTree(CriminalRaw criminals[], int count, int clue_depth);
void      typeString(const char* str, int delayMs);
void      generateRealName(char* out);
void      runGame();

void generateRealName(char* out) {
    const char* last = LAST_NAMES[rand() % LAST_COUNT];
    const char* mid  = FIRST_MID [rand() % FIRST_COUNT];
    const char* end  = FIRST_END [rand() % FIRST_COUNT];
    sprintf(out, "%s%s%s", last, mid, end);
}

void runGame() {
    printf("#########################################################\n");
    printf("#                                                       #\n");
    printf("#     [AI DETECTIVE: BIG DATA EDITION (v3.0)]          #\n");
    printf("#      - 50인의 용의자 & 10대 단서 추적 시스템 -        #\n");
    printf("#                                                       #\n");
    printf("#########################################################\n\n");

    CriminalRaw database[NUM_CRIMINALS];
    for (int i = 0; i < NUM_CRIMINALS; i++) {
        sprintf(database[i].name,
            "용의자 제 %d호 (코드네임: Suspect_%02d)", i + 1, i + 1);
        generateRealName(database[i].realname);
        database[i].age = 20 + rand() % 40;
        for (int j = 0; j < NUM_CLUES; j++) {
            database[i].profile[j] = ((i + j) % (j + 2) == 0) ? 1 : 2;
        }
    }

    typeString("[SYSTEM] 50명의 용의자 프로필 매트릭스 로딩 중...\n", 15);
    typeString("[SYSTEM] 10개 계층 의사결정트리 알고리즘 빌드 중...\n", 15);
    TreeNode* root = buildDecisionTree(database, NUM_CRIMINALS, 0);
    typeString("[SYSTEM] 트리 빌드 완료! 수사를 개시합니다.\n\n", 15);

    TreeNode* currentNode = root;
    while (currentNode != NULL && !IS_LEAF(currentNode)) {
        askQuestion(currentNode);
        int answer = inputAnswer();
        currentNode = classifyCriminal(currentNode, answer);

        printf("\n[AI 추론] 후보군을 압축하고 있습니다... (검색 중)\n");
#ifdef _WIN32
        Sleep(400);
#else
        usleep(400000);
#endif
        printf("---------------------------------------------------------\n");
    }

    printResult(currentNode);
    freeTree(root);
}

int main() {
    srand((unsigned int)time(NULL));

    char choice[10];
    do {
        runGame();

        printf("\n\n>>> 다시 수사를 시작하시겠습니까? (1: 예 / 2: 종료): ");
        if (scanf("%9s", choice) != 1) choice[0] = '2';
        int c; while ((c = getchar()) != '\n' && c != EOF);

        if (strcmp(choice, "1") == 0 || choice[0] == 'y' || choice[0] == 'Y') {
            printf("\n\n[SYSTEM] 새 수사 파일을 불러옵니다...\n\n");
#ifdef _WIN32
            Sleep(800);
#else
            usleep(800000);
#endif
        } else {
            printf("\n[SYSTEM] 수사를 종료합니다. 수고하셨습니다.\n");
            break;
        }
    } while (1);

    return 0;
}

TreeNode* buildDecisionTree(CriminalRaw criminals[], int count, int clue_depth) {
    if (count == 0) return NULL;

    if (clue_depth >= NUM_CLUES || count == 1) {
        char result_buffer[1024] = "";
        if (count == 1) {
            sprintf(result_buffer,
                "%s  (%s, %d세) [단독 범행 유력]",
                criminals[0].name,
                criminals[0].realname,
                criminals[0].age);
        } else {
            strcat(result_buffer, "공동 정범 그룹:\n");
            for (int i = 0; i < count; i++) {
                char tmp[128];
                sprintf(tmp, "   - %s  (%s, %d세)\n",
                    criminals[i].name,
                    criminals[i].realname,
                    criminals[i].age);
                strcat(result_buffer, tmp);
            }
        }
        return createNode(-1, result_buffer);
    }

    CriminalRaw* yes_group = (CriminalRaw*)malloc(sizeof(CriminalRaw) * count);
    CriminalRaw* no_group  = (CriminalRaw*)malloc(sizeof(CriminalRaw) * count);
    int yes_count = 0, no_count = 0;

    for (int i = 0; i < count; i++) {
        if (criminals[i].profile[clue_depth] == 1)
            yes_group[yes_count++] = criminals[i];
        else
            no_group[no_count++] = criminals[i];
    }

    if (yes_count == count || no_count == count) {
        free(yes_group);
        free(no_group);
        return buildDecisionTree(criminals, count, clue_depth + 1);
    }

    TreeNode* parentNode = createNode(clue_depth, CLUE_QUESTIONS[clue_depth]);
    parentNode->left  = buildDecisionTree(yes_group, yes_count, clue_depth + 1);
    parentNode->right = buildDecisionTree(no_group,  no_count,  clue_depth + 1);

    free(yes_group);
    free(no_group);
    return parentNode;
}

TreeNode* createNode(int clue_index, const char* data) {
    TreeNode* newNode = (TreeNode*)malloc(sizeof(TreeNode));
    if (newNode == NULL) exit(1);
    newNode->clue_index = clue_index;
    strncpy(newNode->data, data, sizeof(newNode->data) - 1);
    newNode->data[sizeof(newNode->data) - 1] = '\0';
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

void askQuestion(TreeNode* node) {
    printf("[질문 단계 %d] ", node->clue_index + 1);
    typeString(node->data, 20);
    printf("\n");
}

int inputAnswer() {
    char input[50];
    while (1) {
        printf(">> 선택 (1: 예[Y] / 2: 아니오[N]): ");
        if (scanf("%49s", input) != 1) {
            int c; while ((c = getchar()) != '\n' && c != EOF);
            continue;
        }
        if (strcmp(input, "1") == 0 || input[0] == 'y' || input[0] == 'Y') return 1;
        if (strcmp(input, "2") == 0 || input[0] == 'n' || input[0] == 'N') return 2;
        printf("[알림] 잘못된 입력입니다. 1 또는 2를 입력해주세요.\n");
    }
}

TreeNode* classifyCriminal(TreeNode* node, int answer) {
    if (answer == 1) return node->left;
    return node->right;
}

void printResult(TreeNode* node) {
    printf("\n=========================================================\n");
    typeString(" [PROFILING REPORT] 최종 프로파일링 결과\n", 30);
    printf("=========================================================\n");
    if (node == NULL) {
        printf(" [X] 일치하는 단서의 범인을 찾지 못했습니다. (미제 사건)\n");
    } else {
        printf(" [TARGET] 최종 용의 선상에 오른 인물:\n\n");
        printf("   >> %s\n", node->data);
    }
    printf("=========================================================\n");
}

void typeString(const char* str, int delayMs) {
    while (*str) {
        putchar(*str++);
        fflush(stdout);
#ifdef _WIN32
        Sleep(delayMs);
#else
        usleep(delayMs * 1000);
#endif
    }
}

void freeTree(TreeNode* node) {
    if (node == NULL) return;
    freeTree(node->left);
    freeTree(node->right);
    free(node);
}