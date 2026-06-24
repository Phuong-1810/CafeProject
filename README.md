# CafeProject Qt v2.6.0 - Inventory Deduction + Low Stock Warning

Ứng dụng quản lý quán cà phê viết bằng **C++17 + Qt 6 Widgets + CMake**.

Bản v2.6.0 bổ sung phần quan trọng còn thiếu của nghiệp vụ bán hàng: **khi thêm món vào order thì nguyên liệu trong kho bị trừ ngay**, nếu nguyên liệu xuống dưới mức tối thiểu thì hệ thống cảnh báo. Nếu nhân viên xóa món khỏi order trước khi thanh toán, kho được cộng lại để tránh hao hụt ảo. Bản này vẫn giữ CRUD đầy đủ cho Menu/Bàn/Khuyến mãi/Kho/Ca làm, thanh toán có khách hàng + phương thức thanh toán và comment giải thích vì sao dùng class/method.

---

## 1. Điểm chính của bản v2.6.0

- Full C++ OOP, không dùng C# WinForms và không dùng P/Invoke.
- Qt 6 Widgets, CMake, C++17.
- Giao diện tiếng Việt, font lớn, nút bấm rộng, dễ đọc.
- Có nút **Quay lại Dashboard** ở màn hình bán hàng và quản trị.
- Login để trống hoàn toàn, không tự điền và không hiện gợi ý tài khoản mẫu.
- Mã khuyến mãi trong màn hình bán hàng là `QComboBox`, lấy từ Promotion đang hoạt động.
- Bảng bàn/món/order chọn nguyên dòng và highlight rõ.
- Tab **Menu** có đủ: thêm món, sửa món, xóa món.
- Tab **Bàn** có đủ: thêm bàn, sửa tên bàn, xóa bàn nếu bàn không có order mở.
- Tab **Khuyến mãi** có đủ: thêm mã, sửa mã/tên/%/đơn tối thiểu/trạng thái, xóa mã.
- Tab **Kho** có đủ: thêm nguyên liệu, sửa nguyên liệu, xóa nguyên liệu.
- Khi thêm món vào order, `InventoryManager::reserveForMenuItem()` tự trừ nguyên liệu theo recipe demo.
- Khi xóa món khỏi order, `InventoryManager::restoreForMenuItem()` cộng lại nguyên liệu đã giữ chỗ.
- Nếu kho không đủ, hệ thống chặn thêm món và hiện lý do thiếu nguyên liệu.
- Nếu kho còn bằng/thấp hơn mức tối thiểu, hệ thống hiện cảnh báo tồn kho thấp.
- Data cũ v2.5 được tự bổ sung nguyên liệu demo còn thiếu, không reset dữ liệu người dùng.
- Tab **Ca làm** có đủ: tạo ca, sửa ca, hủy ca, xóa ca.
- Admin không có ca làm cá nhân; Admin chỉ có quyền quản lý ca làm cho Employee.
- Màn hình thanh toán có thêm **Khách hàng** và **Phương thức thanh toán**.
- Payment lưu `customerName`, `method`, `promotionCode`, `finalAmount`, `paidAt` xuống `payments.txt`.
- Báo cáo thống kê doanh thu theo: tiền mặt, chuyển khoản, ví điện tử.
- Dữ liệu trong `data/*.txt` được load lại khi mở app.
- Backup copy toàn bộ file `.txt` hiện có vào thư mục `data/backup_<ngày>`.
- `InputValidator` chặn ký tự làm hỏng file data.
- `FileStorage` đọc số bằng `toInt(&ok)` / `toDouble(&ok)`, bỏ qua dòng lỗi.
- `FileStorage` tương thích ngược file payment cũ v2.3 chưa có customerName.

---

## 2. Vì sao có các class/method mới?


### `MenuManager::updateMenuItem(...)`

Menu là dữ liệu nghiệp vụ, không nên sửa trực tiếp từ `QTableWidget`. UI chỉ lấy dữ liệu từ form, sau đó gọi `MenuManager::updateMenuItem(...)`. Manager tìm đúng `MenuItem`, gọi method `update(...)` của object và lưu lại. Cách này giữ đúng nguyên tắc đóng gói: bảng chỉ hiển thị, manager mới thay đổi dữ liệu.

### `TableManager::updateTableName(...)`

Bàn chỉ cho sửa **tên bàn**, không cho sửa tay trạng thái `Trống/Có khách`. Lý do là trạng thái bàn phải phụ thuộc vào order đang mở. Nếu cho Admin chỉnh tay trạng thái bàn, dữ liệu bán hàng có thể lệch: bàn hiện trống nhưng vẫn còn order chưa thanh toán.

### `PromotionManager::updatePromotion(...)`

Khuyến mãi được chọn ở màn hình bán hàng bằng combobox, nên mã khuyến mãi phải duy nhất. `PromotionManager::updatePromotion(...)` kiểm tra trùng mã trước khi cập nhật để tránh có hai mã giống nhau trong `promotions.txt`.

### `Payment::customerName()`

Thông tin khách hàng không nên chỉ hiện tạm trên giao diện. Khi thanh toán, hệ thống lưu tên khách vào `Payment` để báo cáo hoặc hóa đơn sau này có thể đọc lại.

### `PaymentManager::checkout(...)`

UI không tự tạo Payment. SaleWindow chỉ gửi dữ liệu đầu vào như bàn, mã giảm giá, phương thức và tên khách. `PaymentManager` chịu trách nhiệm tìm order mở, tính giảm giá, đóng order và trả bàn về trạng thái trống. Cách này giữ đúng nguyên tắc tách UI khỏi nghiệp vụ.

### `InventoryManager::updateRecord()` và `deleteRecord()`

Tab Kho cần sửa/xóa thật sự, không chỉ thêm mới. Các thao tác này đặt trong manager để tránh UI sửa trực tiếp `QVector<InventoryRecord>`.

### `InventoryManager::reserveForMenuItem(...)`

Khi nhân viên bấm **Thêm món**, hệ thống không chỉ thêm dòng vào order mà còn phải giữ chỗ nguyên liệu trong kho. Method này kiểm tra recipe của món, xem kho có đủ không, sau đó trừ số lượng nguyên liệu. Nếu không đủ, SaleWindow sẽ chặn thao tác để tránh bán món không còn nguyên liệu.

### `InventoryManager::restoreForMenuItem(...)`

Nếu nhân viên bấm nhầm món rồi xóa khỏi order, nguyên liệu đã bị trừ phải được cộng lại. Việc này đặt trong InventoryManager để logic hoàn kho không phụ thuộc vào giao diện.

### Recipe demo trong `InventoryManager`

Bản demo chưa tạo bảng recipe riêng để tránh project quá nặng, nên dùng recipe mặc định theo tên món:

```text
Cà phê sữa -> Cà phê + Sữa đặc
Trà đào    -> Trà đào
Matcha đá  -> Bột matcha + Sữa đặc
Bánh mì    -> Bánh mì
Tiramisu   -> Tiramisu
```

Cách này giúp demo rõ nghiệp vụ: bán càng nhiều thì kho giảm, kho thấp thì cảnh báo. Nếu phát triển tiếp, phần này có thể tách thành `Recipe` và `RecipeManager`.

### `ShiftManager::updateShift()` và `deleteShift()`

Ca làm là dữ liệu quản trị. Admin có thể sửa ngày/giờ/nhân viên/trạng thái hoặc xóa ca. Logic này nằm trong `ShiftManager`, còn `AdminManagementWindow` chỉ là màn hình nhập liệu.

### `InputValidator`

Dữ liệu được lưu dạng text:

```text
id|field|field|field
```

Nếu người dùng nhập ký tự `|`, lần sau đọc file sẽ bị lệch cột. Vì vậy `InputValidator` được tách riêng để UI và manager dùng chung một quy tắc kiểm tra.

### `AppPaths`

Nếu dùng trực tiếp đường dẫn `data`, app có thể tạo dữ liệu ở nhiều nơi khác nhau:

```text
project/data
build/data
```

`AppPaths::dataDir()` giúp thống nhất: khi chạy file trong thư mục `build/`, dữ liệu vẫn nằm ở `project/data`.

---

## 3. Tài khoản mặc định

| Role | Username | Password |
|---|---|---|
| Admin | `admin` | `admin` |
| Employee | `employee` | `123` |

Thông tin này chỉ ghi trong README, **không hiện trên màn hình đăng nhập**.

---

## 4. Kiến trúc OOP

```text
Qt UI Layer
LoginWindow, DashboardWindow, SaleWindow, AdminManagementWindow
        ↓ signal/slot
Manager Layer
AuthManager, AccountManager, StaffManager, OrderManager, PaymentManager...
        ↓
Domain Object Layer
Account, StaffProfile, MenuItem, CafeTable, Order, Payment, Shift...
        ↓
Storage Layer
FileStorage, PasswordHasher, AppPaths, InputValidator
```

---

## 5. Cấu trúc thư mục

```text
CafeProject_Qt_v2_6/
├── CMakeLists.txt
├── README.md
├── build_windows_qt6.bat
├── run_windows_qt6.bat
├── build_ubuntu_qt6.sh
├── resources/
│   ├── resources.qrc
│   └── style.qss
├── data/
└── src/
    ├── main.cpp
    ├── core/
    │   ├── users/
    │   ├── models/
    │   ├── managers/
    │   ├── storage/
    │   └── utils/
    └── ui/
        ├── LoginWindow
        ├── DashboardWindow
        ├── SaleWindow
        └── AdminManagementWindow
```

---

## 6. Build trên Windows với Qt MinGW

Máy hiện tại dùng Qt:

```text
C:\Qt\6.11.1\mingw_64
C:\Qt\Tools\mingw1310_64
```

Build:

```powershell
.\build_windows_qt6.bat
```

Chạy:

```powershell
.\run_windows_qt6.bat
```

Nếu Qt nằm ở thư mục khác, sửa hai dòng trong `build_windows_qt6.bat` và `run_windows_qt6.bat`:

```bat
set "QT_PATH=C:\Qt\6.11.1\mingw_64"
set "MINGW_PATH=C:\Qt\Tools\mingw1310_64"
```

---

## 7. Build trên Ubuntu

Nếu bạn có Qt 6.11.1 tại:

```bash
~/Qt/6.11.1/gcc_64
```

script sẽ tự ưu tiên dùng bản này.

Build:

```bash
chmod +x build_ubuntu_qt6.sh
./build_ubuntu_qt6.sh
./build/CafeProjectQt
```

Build thủ công:

```bash
rm -rf build
cmake -S . -B build -DCMAKE_PREFIX_PATH=$HOME/Qt/6.11.1/gcc_64 -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)
./build/CafeProjectQt
```

---

## 8. Dữ liệu và backup

Dữ liệu được lưu ở thư mục:

```text
data/
```

Các file chính:

```text
accounts.txt
staff.txt
menuitems.txt
tables.txt
orders.txt
orderitems.txt
payments.txt
promotions.txt
invoices.txt
shifts.txt
inventory.txt
```

`payments.txt` từ v2.4 trở lên lưu thêm tên khách hàng:

```text
paymentId|orderId|method|beforeDiscount|discount|finalAmount|paidAt|promotionCode|customerName
```

Nút **Sao lưu** sẽ tạo thư mục:

```text
data/backup_yyyyMMdd/
```

và copy các file `.txt` hiện tại vào đó.

Lưu ý: bản này là **sao lưu**, chưa phải **khôi phục backup**.

---

## 9. Mô hình kế thừa

```text
User
├── Admin
└── Employee
```

Không dùng:

```cpp
class Admin : public Employee
class Employee : public Admin
```

Lý do: `Admin` và `Employee` là hai loại `User` khác nhau. Quyền truy cập được xử lý bằng `Role` và Dashboard, không ép kế thừa sai ngữ cảnh.

---

## 10. Checklist ổn định v2.6.0

- [x] Login không hiện gợi ý tài khoản mẫu.
- [x] Promotion chọn bằng list, không bắt người dùng nhớ mã.
- [x] Data load lại sau khi tắt/mở app.
- [x] Thêm nhân viên tạo luôn account.
- [x] Sửa được số điện thoại/vị trí nhân viên.
- [x] Admin không có ca làm cá nhân.
- [x] Shift chỉ gán cho Employee.
- [x] Thêm/sửa/xóa món trong Menu.
- [x] Thêm/sửa/xóa bàn, không cho xóa bàn đang có order mở.
- [x] Thêm/sửa/xóa khuyến mãi, có kiểm tra trùng mã.
- [x] Thêm/sửa/hủy/xóa ca làm.
- [x] Thêm/sửa/xóa nguyên liệu kho.
- [x] Thanh toán lưu tên khách hàng.
- [x] Thanh toán lưu phương thức tiền mặt/chuyển khoản/ví điện tử.
- [x] Báo cáo có thống kê theo phương thức thanh toán.
- [x] Chặn ký tự `|` trước khi lưu file.
- [x] Đọc file text có kiểm tra lỗi parse.
- [x] Xóa món cuối cùng trả bàn về Trống.
- [x] Đường dẫn data ổn định hơn giữa Windows/Linux.

---

## 11. Hướng phát triển

- Tách từng màn hình admin riêng thay vì dùng một `AdminManagementWindow` tổng hợp.
- Thêm khôi phục backup.
- Xuất hóa đơn PDF.
- Thêm biểu đồ doanh thu.
- Chuyển FileStorage sang SQLite.
- Thêm unit test cho Manager Layer.
