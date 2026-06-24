#pragma once

#include <QMainWindow>
#include "core/managers/CafeSystem.h"

class QTableWidget;
class QSpinBox;
class QComboBox;
class QLabel;
class QLineEdit;

/**
 * @brief Màn hình bán hàng/đặt món chính.
 *
 * SaleWindow cho phép chọn bàn, chọn món, thêm món vào order và thanh toán.
 * Các bảng dùng chế độ chọn nguyên dòng để người dùng nhìn rõ bàn/món hiện tại.
 */
class SaleWindow : public QMainWindow {
    Q_OBJECT
public:
    SaleWindow(CafeSystem& system, int staffId, QWidget* parent = nullptr);

private slots:
    void onTableSelected();
    void onMenuSelected();
    void addItemToOrder();
    void removeSelectedOrderItem();
    void clearInput();
    void checkout();
    void returnToDashboard();

private:
    void buildUi();
    void refreshTables();
    void refreshMenu();
    /** @brief Làm mới danh sách order, tổng tiền và giảm giá của bàn đang chọn. */
    void refreshOrder();

    /** @brief Nạp các mã khuyến mãi đang hoạt động vào combobox để người dùng chọn. */
    void refreshPromotionCodes();
    void restoreSelection(QTableWidget* table, int id) const;
    /** @brief Định dạng tiền Việt Nam dạng số nguyên kèm ký hiệu đồng. */
    QString money(double value) const;

    /** @brief Trả về mã khuyến mãi thật từ combobox, không dùng text hiển thị. */
    QString currentPromotionCode() const;
    int selectedIdFrom(QTableWidget* table) const;
    int selectedTableId() const;
    int selectedMenuItemId() const;
    int selectedOrderMenuItemId() const;

    CafeSystem& m_system;
    int m_staffId{0};
    QTableWidget* m_tableList{nullptr};
    QTableWidget* m_menuList{nullptr};
    QTableWidget* m_orderList{nullptr};
    QSpinBox* m_quantitySpin{nullptr};
    QComboBox* m_promotionCombo{nullptr};
    QLineEdit* m_customerNameEdit{nullptr};
    QComboBox* m_paymentMethodCombo{nullptr};
    QLabel* m_selectedTableLabel{nullptr};
    QLabel* m_selectedMenuLabel{nullptr};
    QLabel* m_totalLabel{nullptr};
    QLabel* m_discountLabel{nullptr};
    QLabel* m_finalLabel{nullptr};
};
