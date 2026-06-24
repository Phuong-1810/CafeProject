#pragma once
#include <QString>

class FileStorage;

/** @brief Xử lý sao lưu/khôi phục dữ liệu thông qua FileStorage. */
class BackupManager {
public:
    explicit BackupManager(FileStorage& storage);
    bool createBackup(const QString& name);
private:
    FileStorage& m_storage;
};
