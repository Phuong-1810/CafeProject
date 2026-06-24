cmake_minimum_required(VERSION 3.20)

project(CafeProjectQt VERSION 2.6.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Charts Multimedia)

set(PROJECT_SOURCES
    src/main.cpp

    src/core/users/Admin.h
    src/core/users/Employee.h
    src/core/users/User.h
    
    src/core/models/Customer.h

    src/core/models/Account.h
    src/core/models/StaffProfile.h
    src/core/models/Category.h
    src/core/models/MenuItem.h
    src/core/models/CafeTable.h
    src/core/models/OrderItem.h
    src/core/models/Order.h
    src/core/models/Payment.h
    src/core/models/Promotion.h
    src/core/models/Invoice.h
    src/core/models/Shift.h
    src/core/models/InventoryRecord.h
    src/core/models/Enums.h

    src/core/managers/CafeSystem.h
    src/core/managers/CafeSystem.cpp
    src/core/managers/AuthManager.h
    src/core/managers/AuthManager.cpp
    src/core/managers/AccountManager.h
    src/core/managers/AccountManager.cpp
    src/core/managers/StaffManager.h
    src/core/managers/StaffManager.cpp
    src/core/managers/MenuManager.h
    src/core/managers/MenuManager.cpp
    src/core/managers/TableManager.h
    src/core/managers/TableManager.cpp
    src/core/managers/OrderManager.h
    src/core/managers/OrderManager.cpp
    src/core/managers/PromotionManager.h
    src/core/managers/PromotionManager.cpp
    src/core/managers/PaymentManager.h
    src/core/managers/PaymentManager.cpp
    src/core/managers/InvoiceManager.h
    src/core/managers/InvoiceManager.cpp
    src/core/managers/ShiftManager.h
    src/core/managers/ShiftManager.cpp
    src/core/managers/InventoryManager.h
    src/core/managers/InventoryManager.cpp
    src/core/managers/ReportManager.h
    src/core/managers/ReportManager.cpp
    src/core/managers/BackupManager.h
    src/core/managers/BackupManager.cpp
    src/core/managers/CustomerManager.h
    src/core/managers/CustomerManager.cpp

    src/core/storage/FileStorage.h
    src/core/storage/FileStorage.cpp
    src/core/storage/PasswordHasher.h
    src/core/utils/InputValidator.h
    src/core/utils/AppPaths.h

    src/ui/LoginWindow.h
    src/ui/LoginWindow.cpp
    src/ui/DashboardWindow.h
    src/ui/DashboardWindow.cpp
    src/ui/SaleWindow.h
    src/ui/SaleWindow.cpp
    src/ui/AdminManagementWindow.h
    src/ui/AdminManagementWindow.cpp

    resources/resources.qrc
)

qt_add_executable(CafeProjectQt ${PROJECT_SOURCES})

target_include_directories(CafeProjectQt PRIVATE src)

target_link_libraries(CafeProjectQt PRIVATE Qt6::Widgets Qt6::Charts Qt6::Multimedia)

if(MSVC)
    target_compile_options(CafeProjectQt PRIVATE /utf-8)
endif()

set_target_properties(CafeProjectQt PROPERTIES
    WIN32_EXECUTABLE TRUE
)
