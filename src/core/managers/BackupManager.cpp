#include "core/managers/BackupManager.h"
#include "core/storage/FileStorage.h"

BackupManager::BackupManager(FileStorage& storage) : m_storage(storage) {}
bool BackupManager::createBackup(const QString& name) { return m_storage.createBackup(name); }
