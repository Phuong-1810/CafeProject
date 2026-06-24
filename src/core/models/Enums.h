#pragma once

/**
 * @brief Vai trò người dùng trong hệ thống.
 */
enum class Role {
    Employee = 1,
    Admin = 2
};

/**
 * @brief Loại món trong menu.
 */
enum class ItemType {
    Drink,
    Food
};

/**
 * @brief Trạng thái bàn.
 */
enum class TableStatus {
    Empty,
    Occupied
};

/**
 * @brief Trạng thái order.
 */
enum class OrderStatus {
    Open,
    Paid,
    Cancelled
};

/**
 * @brief Trạng thái ca làm.
 */
enum class ShiftStatus {
    Scheduled,
    Working,
    Completed,
    Cancelled,
    Absent
};
