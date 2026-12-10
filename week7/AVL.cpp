#include <algorithm>
#include <iostream>
#include <string>

using namespace std;

// Cấu trúc một nút trong cây AVL
struct NutAVL {
    int khoa, chieuCao = 1;
    NutAVL *trai = nullptr, *phai = nullptr;
    NutAVL(int k) : khoa(k) {}
};

// Lấy chiều cao nút an toàn (nút rỗng có chiều cao 0)
int cao(const NutAVL* p) { return p ? p->chieuCao : 0; }

// Cập nhật chiều cao dựa trên nhánh con cao hơn
void capNhatCao(NutAVL* p) { p->chieuCao = 1 + max(cao(p->trai), cao(p->phai)); }

// Hệ số cân bằng: > 1 là lệch trái, < -1 là lệch phải
int doLech(const NutAVL* p) { return p ? cao(p->trai) - cao(p->phai) : 0; }

// Xoay phải (xử lý mất cân bằng Trái - Trái)
NutAVL* xoayPhai(NutAVL* y) {
    NutAVL* x = y->trai;
    y->trai = x->phai;
    x->phai = y;
    capNhatCao(y);
    capNhatCao(x);
    return x; // Trả về gốc mới
}

// Xoay trái (xử lý mất cân bằng Phải - Phải)
NutAVL* xoayTrai(NutAVL* x) {
    NutAVL* y = x->phai;
    x->phai = y->trai;
    y->trai = x;
    capNhatCao(x);
    capNhatCao(y);
    return y; // Trả về gốc mới
}

// Cập nhật chiều cao và thực hiện xoay nếu nút mất cân bằng
NutAVL* canBang(NutAVL* p) {
    capNhatCao(p);
    int cb = doLech(p);

    if (cb > 1) { // Lệch trái
        if (doLech(p->trai) < 0) p->trai = xoayTrai(p->trai); // Trường hợp Trái - Phải
        return xoayPhai(p);
    }
    if (cb < -1) { // Lệch phải
        if (doLech(p->phai) > 0) p->phai = xoayPhai(p->phai); // Trường hợp Phải - Trái
        return xoayTrai(p);
    }
    return p;
}

// Chèn khóa mới và tự động cân bằng lại từ dưới lên
NutAVL* chen(NutAVL* p, int k) {
    if (!p) return new NutAVL(k);
    if (k < p->khoa) p->trai = chen(p->trai, k);
    else if (k > p->khoa) p->phai = chen(p->phai, k);
    else return p; // Bỏ qua nếu trùng khóa
    return canBang(p);
}

// Xóa khóa khỏi cây và tự động cân bằng lại
NutAVL* xoa(NutAVL* p, int k) {
    if (!p) return nullptr;
    if (k < p->khoa) p->trai = xoa(p->trai, k);
    else if (k > p->khoa) p->phai = xoa(p->phai, k);
    else {
        // Nút có 0 hoặc 1 con: nối thẳng nhánh con còn lại
        if (!p->trai || !p->phai) {
            NutAVL* thayThe = p->trai ? p->trai : p->phai;
            delete p;
            return thayThe;
        }
        // Nút có 2 con: thay bằng nút nhỏ nhất bên phải (kế nhiệm trung tố)
        NutAVL* minPhai = p->phai;
        while (minPhai->trai) minPhai = minPhai->trai;
        p->khoa = minPhai->khoa;
        p->phai = xoa(p->phai, minPhai->khoa);
    }
    return canBang(p);
}

// Tìm kiếm khóa k trong cây
bool timKiem(const NutAVL* p, int k) {
    while (p) {
        if (k == p->khoa) return true;
        p = (k < p->khoa) ? p->trai : p->phai;
    }
    return false;
}

// Duyệt trung tố (Trái -> Gốc -> Phải) để in dãy tăng dần
void duyetTangDan(const NutAVL* p) {
    if (!p) return;
    duyetTangDan(p->trai);
    cout << p->khoa << ' ';
    duyetTangDan(p->phai);
}

// Vẽ cây theo chiều ngang (nhánh phải ở trên, nhánh trái ở dưới)
void veCay(const NutAVL* p, int muc = 0) {
    if (!p) return;
    veCay(p->phai, muc + 1);
    cout << string(muc * 4, ' ') << p->khoa << '\n';
    veCay(p->trai, muc + 1);
}

// Giải phóng bộ nhớ toàn bộ cây theo thứ tự hậu tố
void giaiPhong(NutAVL* p) {
    if (!p) return;
    giaiPhong(p->trai);
    giaiPhong(p->phai);
    delete p;
}

int main() {
    NutAVL* goc = nullptr;

    // Chèn dữ liệu mẫu
    for (int so : {10, 20, 30, 40, 50, 25}) goc = chen(goc, so);

    cout << "Cay AVL sau khi chen 10, 20, 30, 40, 50, 25:\n";
    veCay(goc);

    cout << "Duyet tang dan: ";
    duyetTangDan(goc);
    cout << "\nChieu cao cay: " << cao(goc)
         << "\nTim 30: " << timKiem(goc, 30) << " | Tim 99: " << timKiem(goc, 99) << '\n';

    // Kiểm tra xóa nút có 2 con
    goc = xoa(goc, 40);
    cout << "\nSau khi xoa 40:\n";
    veCay(goc);
    cout << "Duyet tang dan: ";
    duyetTangDan(goc);
    cout << '\n';

    giaiPhong(goc);
    return 0;
}
