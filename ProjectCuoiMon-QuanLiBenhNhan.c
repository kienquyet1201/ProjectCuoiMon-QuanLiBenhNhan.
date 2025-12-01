#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_PATIENTS 100
#define MAX_DISCHARGED 100
#define MAX_VISITS 500

typedef struct {
    char id[12];
    char name[50];
    char phone[15];
    double debt;
    int visitDays;
} Patient;

typedef struct {
    int id;
    char cardId[12];
    char date[12];
    char status[50];
} VisitRecord;

Patient list[MAX_PATIENTS];
int countPatient = 0;

Patient dischargedList[MAX_DISCHARGED];
int countDischarged = 0;

VisitRecord visitList[MAX_VISITS];
int countVisit = 0;
int nextVisitId = 1;

void trimSpaces(char *str) {
    int i, j = 0;
    int len = (int)strlen(str);
    while (len > 0 && str[0] == ' ') {
        for (i = 0; i < len; i++) str[i] = str[i + 1];
        len--;
    }
    while (len > 0 && str[len - 1] == ' ') {
        str[len - 1] = '\0';
        len--;
    }
    for (i = 0; i < len; i++) {
        if (!(str[i] == ' ' && str[i + 1] == ' ')) str[j++] = str[i];
    }
    str[j] = '\0';
}

int readLine(char *buf, int size) {
    if (fgets(buf, size, stdin) == NULL) {
        buf[0] = '\0';
        return 0;
    }
    buf[strcspn(buf, "\n")] = '\0';
    trimSpaces(buf);
    return (int)strlen(buf);
}

int isNumber(const char s[]) {
    int n = (int)strlen(s);
    if (n == 0) return 0;
    for (int i = 0; i < n; i++)
        if (s[i] < '0' || s[i] > '9') return 0;
    return 1;
}

int isValidName(const char s[]) {
    int n = (int)strlen(s);
    if (n == 0) return 0;
    for (int i = 0; i < n; i++) {
        if (!((s[i] >= 'A' && s[i] <= 'Z') ||
              (s[i] >= 'a' && s[i] <= 'z') ||
               s[i] == ' ')) return 0;
    }
    return 1;
}

int isValidCardId(const char s[]) {
    int n = (int)strlen(s);
    if (n == 0 || n > 11) return 0;
    return isNumber(s);
}

int isValidDate(const char date[]) {
    int d, m, y;
    if (sscanf(date, "%d/%d/%d", &d, &m, &y) != 3) return 0;
    if (y < 1900 || y > 9999) return 0;
    if (m < 1 || m > 12) return 0;
    int mdays = 31;
    if (m == 4 || m == 6 || m == 9 || m == 11) mdays = 30;
    else if (m == 2) {
        int leap = (y % 4 == 0 && (y % 100 != 0 || y % 400 == 0));
        mdays = leap ? 29 : 28;
    }
    if (d < 1 || d > mdays) return 0;
    return 1;
}

int findPatientIndex(const char id[]) {
    for (int i = 0; i < countPatient; i++)
        if (strcmp(list[i].id, id) == 0) return i;
    return -1;
}

int findPatientIndexByCardIdInArray(Patient arr[], int total, const char id[]) {
    for (int i = 0; i < total; i++)
        if (strcmp(arr[i].id, id) == 0) return i;
    return -1;
}

int findPatientIndexByCardId(const char id[]) {
    return findPatientIndex(id);
}

int phoneExists(const char Phone[], int ignoreIndex) {
    for (int i = 0; i < countPatient; i++) {
        if (i == ignoreIndex) continue;
        if (strcmp(list[i].phone, Phone) == 0) return 1;
    }
    return 0;
}

int idExists(const char id[]) {
    return findPatientIndex(id) != -1;
}

int idExistsInAll(const char id[]) {
    if (idExists(id)) return 1;
    for (int i = 0; i < countDischarged; i++)
        if (strcmp(dischargedList[i].id, id) == 0) return 1;
    return 0;
}

int getNonEmptyString(char *dest, const char *msg, int maxLen) {
    while (1) {
        printf("%s (Nhan 0 de quay lai): ", msg);
        readLine(dest, maxLen);
        if (strlen(dest) == 0) {
            printf("Khong duoc bo trong. Vui long nhap lai.\n");
            continue;
        }
        if (strcmp(dest, "0") == 0) return 0;
        return 1;
    }
}

int getNonEmptyStringNext(char *dest, const char *msg, int maxLen) {
    while (1) {
        printf("%s : ", msg);
        readLine(dest, maxLen);

        if (strlen(dest) == 0) {
            printf("Khong duoc bo trong. Vui long nhap lai.\n");
            continue;
        }

        return 1;
    }
}

int getOptionalStringNext(char *dest, const char *msg, int maxLen) {
    printf("%s (bo trong de bo qua, nhap 0 de quay lai): ", msg);
    readLine(dest, maxLen);
    if (strlen(dest) == 0 || strcmp(dest, "0") == 0) return 0;
    return 1;
}

void addPatient() {
    if (countPatient >= MAX_PATIENTS) {
        printf("Danh sach da day!!\n");
        return;
    }

    Patient p;
    char buf[128];

    while (1) {
        if (!getNonEmptyString(buf, "Nhap cardId (chi so)", sizeof(buf))) {
            printf("Huy thao tac nhap cardId.\n");
            return;
        }
        if (!isValidCardId(buf)) {
            printf("CardID chi duoc nhap so va toi da 11 chu so. Nhap lai.\n");
            continue;
        }
        if (idExists(buf)) {
            printf("CardID bi trung (dang co benh nhan hien tai). Nhap ID khac.\n");
            continue;
        }
        if (findPatientIndexByCardIdInArray(dischargedList, countDischarged, buf) != -1) {
            printf("CardID da tung duoc su dung cho benh nhan da xuat vien. Khong duoc su dung lai.\n");
            continue;
        }
        strcpy(p.id, buf);
        break;
    }

    while (1) {
        if (!getNonEmptyStringNext(buf, "Nhap ten benh nhan (A-Z, a-z)", sizeof(buf))) {
            printf("Huy thao tac nhap ten.\n");
            return;
        }
        if (!isValidName(buf)) {
            printf("Ten chi duoc chua chu va khoang trang. Nhap lai.\n");
            continue;
        }
        strncpy(p.name, buf, sizeof(p.name)-1); p.name[sizeof(p.name)-1] = '\0';
        break;
    }

    while (1) {
        if (!getNonEmptyStringNext(buf, "Nhap so dien thoai (10 chu so)", sizeof(buf))) {
            printf("Huy thao tac nhap SDT.\n");
            return;
        }
        if (!isNumber(buf) || strlen(buf) != 10) {
            printf("SDT phai la 10 chu so. Nhap lai.\n");
            continue;
        }
        if (phoneExists(buf, -1)) {
            printf("SDT da ton tai. Nhap SDT khac.\n");
            continue;
        }
        strncpy(p.phone, buf, sizeof(p.phone)-1); p.phone[sizeof(p.phone)-1] = '\0';
        break;
    }

    while (1) {
        if (!getNonEmptyStringNext(buf, "Nhap cong no ban dau (so hoac so.co)", sizeof(buf))) {
            printf("Huy thao tac nhap cong no.\n");
            return;
        }
        int ok = 1, dot = 0;
        for (int i = 0; buf[i] != '\0'; i++) {
            if (buf[i] == '.') {
                dot++;
                if (dot > 1) { ok = 0; break; }
            } else if (!isdigit((unsigned char)buf[i])) {
                ok = 0; break;
            }
        }
        if (!ok) {
            printf("Chi duoc nhap so va 1 dau cham. Nhap lai.\n");
            continue;
        }
        p.debt = atof(buf);
        if (p.debt < 0) {
            printf("Cong no khong duoc am. Nhap lai.\n");
            continue;
        }
        break;
    }

    p.visitDays = 0;
    list[countPatient++] = p;
    printf("Tiep nhan benh nhan thanh cong!\n");
}

void updatePatient() {
    char buf[128];
    int index = -1;

    while (1) {
        if (!getNonEmptyString(buf, "Nhap ma benh nhan can cap nhat", sizeof(buf))) {
            printf("Huy thao tac cap nhat.\n");
            return;
        }
        if (findPatientIndexByCardIdInArray(dischargedList, countDischarged, buf) != -1) {
            printf("Khong the cap nhat benh nhan da xuat vien! Nhap lai.\n");
            continue;
        }
        index = findPatientIndex(buf);
        if (index == -1) {
            printf("Khong tim thay benh nhan. Nhap lai.\n");
            continue;
        }
        break;
    }

    if (getOptionalStringNext(buf, "Nhap ten benh nhan moi", sizeof(buf))) {
        if (!isValidName(buf)) {
            printf("Ten khong hop le. Bo qua viec cap nhat ten.\n");
        } else {
            strncpy(list[index].name, buf, sizeof(list[index].name)-1);
            list[index].name[sizeof(list[index].name)-1] = '\0';
        }
    }

    if (getOptionalStringNext(buf, "Nhap SDT moi", sizeof(buf))) {
        if (!isNumber(buf) || strlen(buf) != 10) {
            printf("SDT khong hop le. Bo qua viec cap nhat SDT.\n");
        } else if (phoneExists(buf, index)) {
            printf("SDT da ton tai. Bo qua viec cap nhat SDT.\n");
        } else {
            strncpy(list[index].phone, buf, sizeof(list[index].phone)-1);
            list[index].phone[sizeof(list[index].phone)-1] = '\0';
        }
    }

    if (getOptionalStringNext(buf, "Nhap cong no moi", sizeof(buf))) {
        int ok = 1, dot = 0;
        for (int i = 0; buf[i] != '\0'; i++) {
            if (buf[i] == '.') dot++;
            else if (!isdigit((unsigned char)buf[i])) { ok = 0; break; }
        }
        if (!ok || dot > 1) {
            printf("Cong no khong hop le. Bo qua cap nhat.\n");
        } else {
            double newDebt = atof(buf);
            if (newDebt < 0) printf("Cong no khong duoc am. Bo qua cap nhat.\n");
            else list[index].debt = newDebt;
        }
    }

    printf("Cap nhat thanh cong (hoac da bo qua nhung truong khong hop le).\n");
}

void showCurrentPatients() {
    if (countPatient == 0) {
        printf("Danh sach rong!!\n");
        return;
    }

    int perPage = 2;
    int totalPage = (countPatient + perPage - 1) / perPage;
    int page = 1;
    char buf[32];

    while (1) {
        int start = (page - 1) * perPage;
        int end = start + perPage;
        if (end > countPatient) end = countPatient;

        printf("\n===== TRANG %d / %d =====\n", page, totalPage);
        printf("%-12s %-20s %-15s %-10s %-8s\n",
               "MaBN", "Ten", "SDT", "CongNo", "SoKham");
        printf("--------------------------------------------------------------------\n");

        for (int i = start; i < end; i++) {
            printf("%-12s %-20s %-15s %-10.2lf %-8d\n",
                   list[i].id, list[i].name, list[i].phone, list[i].debt, list[i].visitDays);
        }
        printf("--------------------------------------------------------------------\n");
        printf("N = Trang sau | P = Trang truoc | E = Thoat | So = Nhay den trang\n");
        printf("Lua chon: ");

        readLine(buf, sizeof(buf));
        if (strlen(buf) == 0) {
            printf("Nhap khong duoc rong. Nhap lai.\n");
            continue;
        }

        if (strlen(buf) == 1) {
            char c = toupper(buf[0]);
            if (c == 'N') {
                if (page < totalPage) page++;
                else printf("Ban dang o trang cuoi!\n");
                continue;
            } else if (c == 'P') {
                if (page > 1) page--;
                else printf("Ban dang o trang dau!\n");
                continue;
            } else if (c == 'E') {
                printf("Thoat hien thi danh sach!\n");
                break;
            }
        }

        if (!isNumber(buf)) {
            printf("Nhap sai. Hay nhap N, P, E hoac 1 so trang.\n");
            continue;
        }
        int jump = atoi(buf);
        if (jump >= 1 && jump <= totalPage) page = jump;
        else printf("Trang khong hop le! (1 - %d)\n", totalPage);
    }
}

void dischargePatient() {
    if (countPatient == 0) {
        printf("Danh sach benh nhan rong!!\n");
        return;
    }

    char buf[64];
    int index;

    while (1) {
        if (!getNonEmptyString(buf, "Nhap ma benh nhan can xuat vien (nhap 0 de huy)", sizeof(buf))) {
            printf("Huy thao tac.\n");
            return;
        }
        index = findPatientIndex(buf);
        if (index == -1) {
            printf("Khong tim thay benh nhan. Nhap lai.\n");
            continue;
        }

        if (list[index].debt > 0.0) {
            printf("Benh nhan con cong no %.2lf. Khong the xuat vien.\n", list[index].debt);
            return;
        }

        while (1) {
            printf("Ban co chac muon xuat vien benh nhan %s (Y/N)? ", list[index].name);
            readLine(buf, sizeof(buf));
            if (strlen(buf) == 0) { printf("Nhap Y hoac N. Nhap lai.\n"); continue; }
            char c = toupper(buf[0]);
            if (c == 'Y') {
                dischargedList[countDischarged++] = list[index];
                for (int i = index; i < countPatient - 1; i++)
                    list[i] = list[i + 1];
                countPatient--;
                printf("Xuat vien thanh cong!\n");
                return;
            } else if (c == 'N') {
                printf("Huy xuat vien.\n");
                return;
            } else {
                printf("Nhap Y hoac N. Nhap lai.\n");
            }
        }
    }
}

void showDischargedPatients() {
    if (countDischarged == 0) {
        printf("Chua co benh nhan nao xuat vien!\n");
        return;
    }

    int perPage = 5;
    int totalPage = (countDischarged + perPage - 1) / perPage;
    int page = 1;
    char buf[32];

    while (1) {
        int start = (page - 1) * perPage;
        int end = start + perPage;
        if (end > countDischarged) end = countDischarged;

        printf("\n===== TRANG %d / %d =====\n", page, totalPage);
        printf("%-12s %-20s %-15s %-10s %-8s\n",
               "MaBN", "Ten", "SDT", "CongNo", "SoKham");
        printf("--------------------------------------------------------------------\n");

        for (int i = start; i < end; i++) {
            printf("%-12s %-20s %-15s %-10.2lf %-8d\n",
                   dischargedList[i].id,
                   dischargedList[i].name,
                   dischargedList[i].phone,
                   dischargedList[i].debt,
                   dischargedList[i].visitDays);
        }
        printf("--------------------------------------------------------------------\n");
        printf("N = Trang sau | P = Trang truoc | E = Thoat | So = Nhay den trang\n");
        printf("Lua chon: ");

        readLine(buf, sizeof(buf));
        if (strlen(buf) == 0) continue;
        char c = toupper(buf[0]);
        if (c == 'N' && page < totalPage) page++;
        else if (c == 'P' && page > 1) page--;
        else if (c == 'E') break;
        else if (isNumber(buf)) {
            int jump = atoi(buf);
            if (jump >= 1 && jump <= totalPage) page = jump;
            else printf("Trang khong hop le!\n");
        } else {
            printf("Nhap sai. Hay nhap N, P, E hoac 1 so trang.\n");
        }
    }
}

void recordVisit() {
    if (countPatient == 0) {
        printf("Khong tim thay benh nhan\n");
        return;
    }
    if (countVisit >= MAX_VISITS) {
        printf("Danh sach record kham da day.\n");
        return;
    }

    char cardId[12];
    int idx;

    while (1) {
        printf("Nhap Ma benh nhan can tao record (nhap 0 de huy): ");
        readLine(cardId, sizeof(cardId));
        if (strcmp(cardId, "0") == 0) { printf("Huy thao tac tao record.\n"); return; }
        if (!isValidCardId(cardId)) {
            printf("Thong tin nhap khong hop le. Vui long nhap lai.\n");
            continue;
        }
        idx = findPatientIndex(cardId);
        if (idx == -1) {
            printf("Khong tim thay benh nhan co ma %s. Vui long nhap lai.\n", cardId);
            continue;
        }
        break;
    }

    char date[12];
    while (1) {
        printf("Nhap ngay kham (dd/mm/YYYY): ");
        readLine(date, sizeof(date));
        if (strcmp(date, "0") == 0) { printf("Huy tao record.\n"); return; }
        if (strlen(date) == 0 || !isValidDate(date)) {
            printf("Thong tin ngay khong hop le. Vui long nhap lai.\n");
            continue;
        }
        /* check duplicate */
        int duplicate = 0;
        for (int i = 0; i < countVisit; i++) {
            if (strcmp(visitList[i].cardId, cardId) == 0 &&
                strcmp(visitList[i].date, date) == 0) {
                printf("Benh nhan %s da duoc ghi nhan vao ngay nay roi. Vui long nhap lai.\n", cardId);
                duplicate = 1;
                break;
            }
        }
        if (duplicate) continue;
        break;
    }

    char status[50];
    while (1) {
        printf("Nhap trang thai (VD: Tai kham, Theo doi, ...): ");
        readLine(status, sizeof(status));
        if (strcmp(status, "0") == 0) { printf("Huy tao record.\n"); return; }
        if (strlen(status) == 0) {
            printf("Thong tin trang thai khong duoc bo trong. Nhap lai.\n");
            continue;
        }
        break;
    }

    VisitRecord v;
    v.id = nextVisitId++;
    strcpy(v.cardId, cardId);
    strncpy(v.date, date, sizeof(v.date)-1); v.date[sizeof(v.date)-1] = '\0';
    strncpy(v.status, status, sizeof(v.status)-1); v.status[sizeof(v.status)-1] = '\0';

    visitList[countVisit++] = v;
    list[idx].visitDays += 1;

    printf("Ghi nhan lich kham ngay %s cho benh nhan %s thanh cong. ID Rec = %d\n",
           date, cardId, v.id);
}

void viewVisitHistory() {
    if (countPatient == 0) {
        printf("Khong tim thay benh nhan\n");
        return;
    }

    char cardId[12];
    int idx;

    while (1) {
        printf("Nhap Ma benh nhan can xem lich kham (nhap 0 de quay lai): ");
        readLine(cardId, sizeof(cardId));
        if (strcmp(cardId, "0") == 0) return;
        if (!isValidCardId(cardId)) {
            printf("Thong tin nhap khong hop le. Vui long nhap lai.\n");
            continue;
        }
        idx = findPatientIndex(cardId);
        if (idx == -1) {
            printf("Khong tim thay benh nhan. Vui long nhap lai.\n");
            continue;
        }
        break;
    }

    int found = 0;
    printf("Lich su kham benh cua %s (%s):\n",
           list[idx].name, list[idx].id);
    printf("%-8s %-12s %-20s\n", "ID Rec", "Ngay kham", "Trang thai");
    printf("----------------------------------------------\n");
    for (int i = 0; i < countVisit; i++) {
        if (strcmp(visitList[i].cardId, cardId) == 0) {
            found = 1;
            printf("%-8d %-12s %-20s\n",
                   visitList[i].id,
                   visitList[i].date,
                   visitList[i].status);
        }
    }
    if (!found) {
        printf("Chua co lich su kham nao.\n");
    }
}

void displayVisitRecords() {
    if (countVisit == 0) {
        printf("\n\n===== DANH SACH HO SO KHAM BENH =====\n");
        printf("Chua co ho so nao!\n");
        return;
    }

    printf("\n\n===== DANH SACH HO SO KHAM BENH =====\n");

    for (int i = 0; i < countVisit; i++) {
        printf("\n-----------------------------------------\n");
        printf("Ma ho so      : %d\n", visitList[i].id);
        printf("Ma the BN     : %s\n", visitList[i].cardId);
        printf("Ngay kham     : %s\n", visitList[i].date);
        printf("Chan doan     : %s\n", visitList[i].status);
        printf("-----------------------------------------\n");
    }
}

void showPatientsMenu() {
    while (1) {
        char buf[32];
        int choice;

        printf("\n===== HIEN THI DANH SACH =====\n");
        printf("1. Benh nhan dang nam vien\n");
        printf("2. Benh nhan da xuat vien\n");
        printf("0. Quay lai\n");
        printf("Lua chon: ");
        readLine(buf, sizeof(buf));
        if (!isNumber(buf)) { printf("Nhap so hop le. Nhap lai.\n"); continue; }
        choice = atoi(buf);
        if (choice == 0) return;
        else if (choice == 1) showCurrentPatients();
        else if (choice == 2) showDischargedPatients();
        else printf("Lua chon khong hop le. Nhap lai.\n");
    }
}

void visitRecordsMenu() {
    char buf[32];
    while (1) {
        printf("\n===== MENU HO SO KHAM =====\n");
        printf("1. Tao record kham\n");
        printf("2. Xem lich su theo benh nhan\n");
        printf("3. Hien thi tat ca record\n");
        printf("0. Quay lai\n");
        printf("Lua chon: ");

        readLine(buf, sizeof(buf));

        if (!isNumber(buf)) {
            printf("Lua chon khong hop le.\n");
            continue;
        }

        int c = atoi(buf);

        if (c == 0) break;
        else if (c == 1) recordVisit();
        else if (c == 2) viewVisitHistory();
        else if (c == 3) displayVisitRecords();
        else printf("Lua chon khong hop le.\n");
    }
}

int menuPatient() {
    char buf[32];
    int choice;
    while (1) {
        printf("\n===== QUAN LY BENH NHAN =====\n");
        printf("1. Tiep nhan benh nhan (Them moi)\n");
        printf("2. Cap nhat thong tin benh nhan\n");
        printf("3. Xuat vien benh nhan\n");
        printf("4. Hien thi danh sach benh nhan\n");
        printf("5. Tim kiem theo ten\n");
        printf("6. Sap xep theo debt\n");
        printf("0. Quay lai menu chinh\n");
        printf("Lua chon: ");
        readLine(buf, sizeof(buf));
        if (!isNumber(buf)) { printf("Nhap so hop le. Nhap lai.\n"); continue; }
        choice = atoi(buf);
        if (choice < 0 || choice > 6) { printf("Lua chon 0-6. Nhap lai.\n"); continue; }
        return choice;
    }
}

int menuAll() {
    char buf[32];
    int choice;
    while (1) {
        printf("\n===== HE THONG QUAN LY PHONG KHAM =====\n");
        printf("1. Quan ly Benh nhan\n");
        printf("2. Quan ly Ho so kham\n");
        printf("0. Thoat\n");
        printf("Lua chon: ");
        readLine(buf, sizeof(buf));
        if (!isNumber(buf)) { printf("Nhap so hop le. Nhap lai.\n"); continue; }
        choice = atoi(buf);
        if (choice < 0 || choice > 2) { printf("Lua chon 0-2. Nhap lai.\n"); continue; }
        return choice;
    }
}

void searchPatientByName() {
    if (countPatient == 0) {
        printf("Danh sach benh nhan rong.\n");
        return;
    }

    char key[50];
    if (!getNonEmptyString(key, "Nhap chuoi tim kiem (ten hoac id, 0 de quay lai)", sizeof(key))) return;

    int found = 0;

    printf("%-12s %-25s %-15s %-10s %-8s\n",
           "MaBN", "Ten", "SDT", "Debt", "SoKham");
    printf("---------------------------------------------------------------------\n");

    for (int i = 0; i < countPatient; i++) {
        if (strstr(list[i].name, key) != NULL || strstr(list[i].id, key) != NULL) {
            printf("%-12s %-25s %-15s %-10.2lf %-8d\n",
                   list[i].id, list[i].name, list[i].phone, list[i].debt, list[i].visitDays);
            found = 1;
        }
    }

    if (!found) {
        printf("Khong tim thay benh nhan phu hop.\n");
    }
}

void sortPatientsByDebt() {
    if (countPatient == 0) {
        printf("Danh sach benh nhan rong.\n");
        return;
    }

    char buf[32];
    int choice;
    while (1) {
        printf("1 - Sap tang dan theo Debt\n2 - Sap giam dan theo Debt\nLua chon: ");
        readLine(buf, sizeof(buf));
        if (!isNumber(buf)) { printf("Nhap so 1 hoac 2. Nhap lai.\n"); continue; }
        choice = atoi(buf);
        if (choice != 1 && choice != 2) { printf("Chi chon 1 hoac 2. Nhap lai.\n"); continue; }
        break;
    }

    for (int i = 0; i < countPatient - 1; i++) {
        for (int j = i + 1; j < countPatient; j++) {
            int swap = (choice == 1) ? (list[i].debt > list[j].debt) : (list[i].debt < list[j].debt);
            if (swap) {
                Patient tmp = list[i];
                list[i] = list[j];
                list[j] = tmp;
            }
        }
    }

    printf("Da sap xep xong. Danh sach:\n");
    showCurrentPatients();
}

int main() {
    while (1) {
        int choice = menuAll();
        if (choice == 0) { printf("Thoat chuong trinh...\n"); break; }

        if (choice == 1) {
            while (1) {
                int sub = menuPatient();
                if (sub == 0) break;
                switch (sub) {
                    case 1: addPatient(); break;
                    case 2: updatePatient(); break;
                    case 3: dischargePatient(); break;
                    case 4: showPatientsMenu(); break;
                    case 5: searchPatientByName(); break;
                    case 6: sortPatientsByDebt(); break;
                    default: break;
                }
            }
        } else if (choice == 2) {
            visitRecordsMenu();
        }
    }
    return 0;
}
