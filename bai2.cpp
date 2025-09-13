#include <iostream>
using namespace std;

struct Node {
    float heSo;
    int soMu;
    Node* link;
};

struct List {
    Node* first, * last;
};

// Kh?i t?o danh sách r?ng
void init(List& l) {
    l.first = l.last = NULL;
}

// T?o m?t node m?i
Node* GetNode(float heSo, int soMu) {
    Node* p = new Node;
    if (p == NULL) return NULL;
    p->heSo = heSo;
    p->soMu = soMu;
    p->link = NULL;
    return p;
}

// Thêm node vào cu?i danh sách
void AddLast(List& l, Node* new_ele) {
    if (l.first == NULL)
        l.first = l.last = new_ele;
    else {
        l.last->link = new_ele;
        l.last = new_ele;
    }
}

// Thêm node t? d? li?u
void InsertLast(List& l, float heSo, int soMu) {
    Node* new_ele = GetNode(heSo, soMu);
    if (new_ele == NULL) return;
    AddLast(l, new_ele);
}

// Hàm nh?p da th?c
void NhapDaThuc(List& l) {
    float heSo;
    int soMu;
    cout << "\nBat dau nhap da thuc (Nhap he so = 0 de ket thuc):\n";
    do {
        cout << "Nhap he so: ";
        cin >> heSo;
        if (heSo == 0)
            break;
        cout << "Nhap so mu: ";
        cin >> soMu;
        InsertLast(l, heSo, soMu);
    } while (true);
    cout << "Da nhap da thuc xong.\n";
}

// Hàm xu?t danh sách da th?c
void XuatDanhSach(List l) {
    Node* p = l.first;
    while (p != NULL) {
        if (p != l.first && p->heSo > 0)
            cout << " + ";
        if (p->soMu == 0)
            cout << p->heSo;
        else if (p->soMu == 1)
            cout << p->heSo << "x";
        else
            cout << p->heSo << "x^" << p->soMu;
        p = p->link;
    }
    cout << endl;
}

// Hàm hoán v?
void Swap1(float& a, float& b) {
    float temp = a;
    a = b;
    b = temp;
}

void Swap2(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

// S?p x?p danh sách gi?m d?n theo s? mu
void InterchangeSort(List& l) {
    for (Node* p = l.first; p != NULL; p = p->link) {
        for (Node* q = p->link; q != NULL; q = q->link) {
            if (p->soMu < q->soMu) {
                Swap1(p->heSo, q->heSo);
                Swap2(p->soMu, q->soMu);
            }
        }
    }
}

// C?ng hai da th?c
void CongDaThuc(List d1, List d2, List& d3) {
    init(d3);
    Node* p = d1.first;
    Node* q = d2.first;

    while (p && q) {
        if (p->soMu == q->soMu) {
            float tongHeSo = p->heSo + q->heSo;
            if (tongHeSo != 0)
                InsertLast(d3, tongHeSo, p->soMu);
            p = p->link;
            q = q->link;
        } else if (p->soMu > q->soMu) {
            InsertLast(d3, p->heSo, p->soMu);
            p = p->link;
        } else {
            InsertLast(d3, q->heSo, q->soMu);
            q = q->link;
        }
    }

    while (p) {
        InsertLast(d3, p->heSo, p->soMu);
        p = p->link;
    }

    while (q) {
        InsertLast(d3, q->heSo, q->soMu);
        q = q->link;
    }
}

// Chuong trình chính
int main() {
    List d1, d2, d3;
    init(d1);
    init(d2);
    init(d3);

    cout << "\nNhap da thuc thu nhat:\n";
    NhapDaThuc(d1);
    InterchangeSort(d1);
    cout << "\nDa thuc thu nhat (da sap xep): ";
    XuatDanhSach(d1);

    cout << "\nNhap da thuc thu hai:\n";
    NhapDaThuc(d2);
    InterchangeSort(d2);
    cout << "\nDa thuc thu hai (da sap xep): ";
    XuatDanhSach(d2);

    CongDaThuc(d1, d2, d3);
    cout << "\nTong hai da thuc: ";
    XuatDanhSach(d3);

    return 0;
}

