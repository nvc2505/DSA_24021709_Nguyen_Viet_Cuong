#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

// Cấu trúc một nút trong cây 2-3 (chứa 1-2 khóa khi ổn định, tối đa 3 khóa tạm thời khi tràn)
struct Nut23 {
    vector<int> khoa;       // Danh sách các khóa được sắp xếp tăng dần
    vector<Nut23*> con;     // Danh sách con trỏ tới các nút con (2 hoặc 3 con; rỗng nếu là lá)

    bool laLa() const { return con.empty(); }
};

class Cay23 {
public:
    Nut23* goc = nullptr;

    // Hàm hủy: giải phóng toàn bộ bộ nhớ động của cây
    ~Cay23() { giaiPhong(goc); }

    // Tìm kiếm khóa x trong cây (trả về true nếu tồn tại)
    bool timKiem(int x) const {
        for (Nut23* p = goc; p;) {
            int i = timViTri(p, x);
            // Nếu khóa tại vị trí i đúng bằng x thì đã tìm thấy
            if (i < (int)p->khoa.size() && p->khoa[i] == x) return true;
            // Nếu là nút lá thì dừng, ngược lại đi xuống nhánh con thứ i
            p = p->laLa() ? nullptr : p->con[i];
        }
        return false;
    }

    // Thêm một khóa mới vào cây
    void them(int x) {
        // Trường hợp cây đang rỗng: tạo nút gốc mới
        if (!goc) {
            goc = new Nut23{{x}, {}};
            return;
        }

        int khoaDayLen;
        // Nếu nút gốc bị tràn và tách đôi, tạo gốc mới làm tăng chiều cao cây lên 1
        if (Nut23* nhanhPhai = themDeQuy(goc, x, khoaDayLen)) {
            goc = new Nut23{{khoaDayLen}, {goc, nhanhPhai}};
        }
    }

    // Duyệt trung tố (In-order) để in toàn bộ khóa theo thứ tự tăng dần
    void duyetTangDan(Nut23* p) const {
        if (!p) return;
        for (size_t i = 0; i < p->khoa.size(); i++) {
            if (!p->laLa()) duyetTangDan(p->con[i]); // Duyệt nhánh con bên trái khóa thứ i
            cout << p->khoa[i] << ' ';                // In khóa thứ i
        }
        // Duyệt nhánh con ngoài cùng bên phải
        if (!p->laLa()) duyetTangDan(p->con.back());
    }

    // Duyệt theo chiều rộng (BFS) để in cấu trúc cây theo từng tầng
    void inTheoTang() const {
        vector<Nut23*> q = goc ? vector<Nut23*>{goc} : vector<Nut23*>{};
        for (int tang = 0; !q.empty(); tang++) {
            cout << "Tang " << tang << ": ";
            vector<Nut23*> keTiep; // Lưu các nút của tầng dưới

            for (Nut23* p : q) {
                cout << '[';
                for (size_t i = 0; i < p->khoa.size(); i++) {
                    cout << (i ? "|" : "") << p->khoa[i];
                }
                cout << "] ";
                // Đưa toàn bộ con của nút hiện tại vào hàng đợi tầng kế tiếp
                keTiep.insert(keTiep.end(), p->con.begin(), p->con.end());
            }
            cout << '\n';
            q = move(keTiep);
        }
    }

private:
    // Tìm chỉ số đầu tiên trong mảng khóa của nút p có giá trị >= x
    static int timViTri(const Nut23* p, int x) {
        return lower_bound(p->khoa.begin(), p->khoa.end(), x) - p->khoa.begin();
    }

    // Đệ quy chèn x vào cây con gốc p.
    // Trả về con trỏ tới nút mới tách bên phải (và gán khóa đẩy lên vào khoaDayLen) nếu p bị tràn.
    // Trả về nullptr nếu không có sự tách nút nào xảy ra.
    Nut23* themDeQuy(Nut23* p, int x, int& khoaDayLen) {
        int i = timViTri(p, x);
        // Bỏ qua nếu khóa x đã tồn tại trong nút
        if (i < (int)p->khoa.size() && p->khoa[i] == x) return nullptr;

        if (p->laLa()) {
            // Nếu là nút lá: chèn trực tiếp x vào đúng vị trí đã tìm
            p->khoa.insert(p->khoa.begin() + i, x);
        } else {
            // Nếu là nút trong: đệ quy chèn xuống nhánh con thứ i
            int khoaCon;
            Nut23* conPhai = themDeQuy(p->con[i], x, khoaCon);
            if (!conPhai) return nullptr; // Nút con không bị tách -> kết thúc

            // Nút con bị tách: nhận khóa đẩy lên và gắn nhánh con phải mới vào ngay sau con thứ i
            p->khoa.insert(p->khoa.begin() + i, khoaCon);
            p->con.insert(p->con.begin() + i + 1, conPhai);
        }

        // Nút chưa bị tràn (tối đa 2 khóa) -> không cần tách
        if (p->khoa.size() < 3) return nullptr;

        // Xử lý tràn (nút đang có 3 khóa): tách đôi nút p
        // Giữ lại khóa[0] ở nút p (nửa trái), đẩy khóa[1] lên cha, chuyển khóa[2] sang nút mới (nửa phải)
        khoaDayLen = p->khoa[1];
        Nut23* phai = new Nut23{{p->khoa[2]}, {}};
        p->khoa.resize(1);

        // Nếu p không phải nút lá, chia đều 4 con (2 con đầu cho p, 2 con cuối cho nút phải)
        if (!p->laLa()) {
            phai->con = {p->con[2], p->con[3]};
            p->con.resize(2);
        }
        return phai;
    }

    // Đệ quy giải phóng bộ nhớ theo thứ tự duyệt hậu tố (Post-order)
    static void giaiPhong(Nut23* p) {
        if (!p) return;
        for (Nut23* c : p->con) giaiPhong(c);
        delete p;
    }
};

int main() {
    Cay23 cay;

    // Chèn lần lượt các khóa và in trạng thái cây sau mỗi bước để quan sát quá trình tách nút
    for (int so : {10, 20, 30, 40, 50, 60, 70, 5, 15, 25}) {
        cay.them(so);
        cout << "\nSau khi them " << so << ":\n";
        cay.inTheoTang();
    }

    // Kiểm tra duyệt tăng dần và tìm kiếm
    cout << "\nDuyet tang dan: ";
    cay.duyetTangDan(cay.goc);
    cout << "\nTim 40: " << cay.timKiem(40) << " | Tim 99: " << cay.timKiem(99) << '\n';

    return 0;
}

