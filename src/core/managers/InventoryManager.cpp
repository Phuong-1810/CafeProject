#include "core/managers/InventoryManager.h"
#include <QtGlobal>

InventoryManager::InventoryManager(QVector<InventoryRecord>& records) : m_records(records) {}

bool InventoryManager::addRecord(const QString& name, double quantity, const QString& unit, double minQuantity) {
    if (name.trimmed().isEmpty() || unit.trimmed().isEmpty() || quantity < 0 || minQuantity < 0) return false;
    m_records.push_back(InventoryRecord(nextRecordId(), name.trimmed(), quantity, unit.trimmed(), minQuantity));
    return true;
}

bool InventoryManager::updateRecord(int id, const QString& name, double quantity, const QString& unit, double minQuantity) {
    if (name.trimmed().isEmpty() || unit.trimmed().isEmpty() || quantity < 0 || minQuantity < 0) return false;
    if (auto* r = findRecordById(id)) {
        // InventoryRecord không expose setter từng field để tránh sửa lẻ thiếu dữ liệu,
        // nên thay cả object bằng bản ghi mới cùng id. relatedMenuItemId vẫn được giữ
        // để tương thích dữ liệu cũ nếu sau này muốn map trực tiếp món -> nguyên liệu.
        *r = InventoryRecord(id, name.trimmed(), quantity, unit.trimmed(), minQuantity, r->relatedMenuItemId());
        return true;
    }
    return false;
}

bool InventoryManager::deleteRecord(int id) {
    for (int i = 0; i < m_records.size(); ++i) {
        if (m_records[i].id() == id) { m_records.removeAt(i); return true; }
    }
    return false;
}

bool InventoryManager::importStock(int id, double quantity) {
    if (quantity <= 0) return false;
    if (auto* r = findRecordById(id)) { r->importStock(quantity); return true; }
    return false;
}

bool InventoryManager::exportStock(int id, double quantity) {
    if (quantity <= 0) return false;
    if (auto* r = findRecordById(id)) {
        if (r->quantity() + 0.000001 < quantity) return false;
        r->exportStock(quantity);
        return true;
    }
    return false;
}

InventoryManager::StockResult InventoryManager::reserveForMenuItem(int menuItemId, const QString& menuItemName, int quantity) {
    StockResult result;
    if (quantity <= 0) {
        result.ok = false;
        result.message = QStringLiteral("Số lượng món phải lớn hơn 0.");
        return result;
    }

    const auto recipe = recipeForMenuItem(menuItemId, menuItemName);
    if (recipe.isEmpty()) {
        result.ok = false;
        result.message = QStringLiteral("Món '%1' chưa có công thức nguyên liệu trong kho. Hãy thêm nguyên liệu trùng tên hoặc cập nhật recipe trong InventoryManager.")
                             .arg(menuItemName);
        return result;
    }

    QStringList missingOrNotEnough;
    for (const auto& usage : recipe) {
        const auto* record = findRecordById(usage.recordId);
        if (!record) {
            missingOrNotEnough << QStringLiteral("Thiếu nguyên liệu: %1").arg(usage.recordName);
            continue;
        }

        const double required = usage.amountPerItem * quantity;
        if (record->quantity() + 0.000001 < required) {
            missingOrNotEnough << QStringLiteral("%1 còn %2 %3, cần %4 %3")
                                      .arg(record->name())
                                      .arg(record->quantity(), 0, 'f', 2)
                                      .arg(record->unit())
                                      .arg(required, 0, 'f', 2);
        }
    }

    if (!missingOrNotEnough.isEmpty()) {
        result.ok = false;
        result.message = QStringLiteral("Không đủ nguyên liệu để thêm món:\n- %1").arg(missingOrNotEnough.join("\n- "));
        return result;
    }

    // Chỉ trừ kho sau khi tất cả nguyên liệu đã được kiểm tra đủ. Nếu trừ từng
    // nguyên liệu trước rồi mới phát hiện một nguyên liệu thiếu thì dữ liệu kho
    // sẽ bị sai. Đây là kiểm tra kiểu "all-or-nothing" đơn giản cho demo.
    for (const auto& usage : recipe) {
        if (auto* record = findRecordById(usage.recordId)) {
            record->exportStock(usage.amountPerItem * quantity);
            if (record->isLowStock()) {
                result.warnings << QStringLiteral("%1 còn %2 %3, đã chạm mức cảnh báo tối thiểu %4 %3")
                                       .arg(record->name())
                                       .arg(record->quantity(), 0, 'f', 2)
                                       .arg(record->unit())
                                       .arg(record->minQuantity(), 0, 'f', 2);
            }
        }
    }

    return result;
}

void InventoryManager::restoreForMenuItem(int menuItemId, const QString& menuItemName, int quantity) {
    if (quantity <= 0) return;
    for (const auto& usage : recipeForMenuItem(menuItemId, menuItemName)) {
        if (auto* record = findRecordById(usage.recordId)) {
            record->importStock(usage.amountPerItem * quantity);
        }
    }
}

QVector<InventoryRecord> InventoryManager::lowStockRecords() const {
    QVector<InventoryRecord> r;
    for (const auto& x : m_records) if (x.isLowStock()) r.push_back(x);
    return r;
}

QStringList InventoryManager::lowStockWarningMessages() const {
    QStringList warnings;
    for (const auto& r : m_records) {
        if (r.isLowStock()) {
            warnings << QStringLiteral("%1 còn %2 %3, tối thiểu %4 %3")
                            .arg(r.name())
                            .arg(r.quantity(), 0, 'f', 2)
                            .arg(r.unit())
                            .arg(r.minQuantity(), 0, 'f', 2);
        }
    }
    return warnings;
}

const QVector<InventoryRecord>& InventoryManager::records() const { return m_records; }

int InventoryManager::nextRecordId() const {
    int id = 1;
    for (const auto& r : m_records) id = qMax(id, r.id()+1);
    return id;
}

InventoryRecord* InventoryManager::findRecordById(int id) {
    for (auto& r : m_records) if (r.id() == id) return &r;
    return nullptr;
}

InventoryRecord* InventoryManager::findRecordByName(const QString& name) {
    const QString target = normalizeName(name);
    for (auto& r : m_records) {
        if (normalizeName(r.name()) == target) return &r;
    }
    return nullptr;
}

const InventoryRecord* InventoryManager::findRecordByName(const QString& name) const {
    const QString target = normalizeName(name);
    for (const auto& r : m_records) {
        if (normalizeName(r.name()) == target) return &r;
    }
    return nullptr;
}

QString InventoryManager::normalizeName(const QString& value) const {
    return value.trimmed().simplified().toLower();
}

QVector<InventoryManager::IngredientUsage> InventoryManager::recipeForMenuItem(int menuItemId, const QString& menuItemName) const {
    QVector<IngredientUsage> result;

    auto containsRecord = [&result](int id) {
        for (const auto& usage : result) if (usage.recordId == id) return true;
        return false;
    };

    auto addIngredient = [&](const QString& inventoryName, double amountPerItem) {
        if (amountPerItem <= 0) return;
        if (const auto* record = findRecordByName(inventoryName)) {
            if (!containsRecord(record->id())) {
                result.push_back({record->id(), record->name(), amountPerItem});
            }
        }
    };

    // Ưu tiên mapping trực tiếp nếu dữ liệu cũ/sau này có relatedMenuItemId.
    // Mỗi món sẽ tiêu hao 1 đơn vị nguyên liệu liên kết trực tiếp. Cách này cho
    // phép mở rộng mà không cần sửa UI nếu sau này thêm cột chọn món liên quan.
    for (const auto& record : m_records) {
        if (record.relatedMenuItemId() == menuItemId && !containsRecord(record.id())) {
            result.push_back({record.id(), record.name(), 1.0});
        }
    }

    const QString name = normalizeName(menuItemName);

    // Recipe mặc định cho dữ liệu demo. Lượng tiêu hao nhỏ để dễ test: bấm nhiều
    // lần sẽ thấy kho giảm dần, khi xuống dưới minQuantity thì UI báo cảnh báo.
    if (name.contains(QStringLiteral("cà phê"))) {
        addIngredient(QStringLiteral("Cà phê"), 0.02);     // kg/ly
        if (name.contains(QStringLiteral("sữa"))) {
            addIngredient(QStringLiteral("Sữa đặc"), 0.10); // lon/ly
        }
    }

    if (name.contains(QStringLiteral("trà đào"))) {
        addIngredient(QStringLiteral("Trà đào"), 0.20);     // chai/ly
    }

    if (name.contains(QStringLiteral("matcha"))) {
        addIngredient(QStringLiteral("Bột matcha"), 0.03);  // kg/ly
        addIngredient(QStringLiteral("Sữa đặc"), 0.05);     // lon/ly
    }

    if (name.contains(QStringLiteral("bánh mì"))) {
        addIngredient(QStringLiteral("Bánh mì"), 1.0);      // ổ/phần
    }

    if (name.contains(QStringLiteral("tiramisu"))) {
        addIngredient(QStringLiteral("Tiramisu"), 1.0);     // miếng/phần
    }

    // Fallback cho món mới: nếu có nguyên liệu trùng tên món thì trừ 1 đơn vị.
    // Ví dụ Admin thêm món "Nước suối" và trong kho có nguyên liệu "Nước suối".
    if (result.isEmpty()) {
        for (const auto& record : m_records) {
            const QString inventoryName = normalizeName(record.name());
            if (!inventoryName.isEmpty() && (name == inventoryName || name.contains(inventoryName) || inventoryName.contains(name))) {
                result.push_back({record.id(), record.name(), 1.0});
                break;
            }
        }
    }

    return result;
}
