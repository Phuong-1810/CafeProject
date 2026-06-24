#pragma once

#include <QMainWindow>
#include "core/managers/CafeSystem.h"

class QTabWidget;
class QTableWidget;

/**
 * @brief Màn hình quản trị tổng hợp các nhóm chức năng của Admin.
 *
 * Cửa sổ này có nút Quay lại Dashboard, các tab quản lý dữ liệu và lưu ngay
 * sau mỗi thao tác để dữ liệu không mất khi thoát ứng dụng.
 */
class AdminManagementWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit AdminManagementWindow(CafeSystem& system, QWidget* parent = nullptr);

private slots:
    void addMenuItem();
    void editSelectedMenuItem();
    void deleteMenuItem();
    void addTable();
    void editSelectedTable();
    void deleteSelectedTable();
    void addPromotion();
    void editSelectedPromotion();
    void deleteSelectedPromotion();
    void addStaffWithAccount();
    void editSelectedStaff();
    void toggleSelectedStaffActive();
    void addInventory();
    void editSelectedInventory();
    void deleteSelectedInventory();
    void addShift();
    void editSelectedShift();
    void cancelSelectedShift();
    void deleteSelectedShift();
    void createBackup();
    void returnToDashboard();

private:
    void buildUi();
    QWidget* createMenuTab();
    QWidget* createTableTab();
    QWidget* createPromotionTab();
    QWidget* createStaffTab();
    QWidget* createShiftTab();
    QWidget* createInventoryTab();
    QWidget* createReportTab();
    QWidget* createBackupTab();
    void refreshAll();
    void fillMenu();
    void fillTables();
    void fillPromotions();
    void fillStaff();
    void fillShifts();
    void fillInventory();
    void fillReports();
    int selectedId(QTableWidget* table) const;
    QString staffName(int staffId) const;
    QString shiftStatusText(ShiftStatus status) const;
    bool isEmployeeStaff(int staffId) const;
    bool tableHasOpenOrder(int tableId) const;

    CafeSystem& m_system;
    QTabWidget* m_tabs{nullptr};
    QTableWidget* m_menuTable{nullptr};
    QTableWidget* m_tableTable{nullptr};
    QTableWidget* m_promotionTable{nullptr};
    QTableWidget* m_staffTable{nullptr};
    QTableWidget* m_shiftTable{nullptr};
    QTableWidget* m_inventoryTable{nullptr};
    QTableWidget* m_reportTable{nullptr};
};
