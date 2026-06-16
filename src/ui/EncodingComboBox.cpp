#include "EncodingComboBox.h"

EncodingComboBox::EncodingComboBox(QWidget* parent)
    : QComboBox(parent)
    , m_autoDetectEnabled(true)
    , m_codecManager(CodecManager::instance())
{
    populateEncodings();
    
    connect(this, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &EncodingComboBox::onCurrentIndexChanged);
}

void EncodingComboBox::populateEncodings() {
    clear();
    
    addItem("Auto-Detect");
    
    insertSeparator(1);
    
    QStringList encodings = m_codecManager->supportedEncodings();
    for (const QString& encoding : encodings) {
        addItem(encoding);
    }
    
    setCurrentIndex(0);
}

void EncodingComboBox::setCurrentEncoding(const QString& encoding) {
    if (encoding.isEmpty() || encoding == "Auto-Detect") {
        setCurrentIndex(0);
        return;
    }
    
    int index = findText(encoding);
    if (index >= 0) {
        setCurrentIndex(index);
    }
}

QString EncodingComboBox::currentEncoding() const {
    if (currentIndex() == 0) {
        return "Auto-Detect";
    }
    return currentText();
}

void EncodingComboBox::setAutoDetectEnabled(bool enabled) {
    m_autoDetectEnabled = enabled;
    
    if (enabled) {
        if (itemText(0) != "Auto-Detect") {
            insertItem(0, "Auto-Detect");
        }
    } else {
        if (itemText(0) == "Auto-Detect") {
            removeItem(0);
        }
    }
}

void EncodingComboBox::onCurrentIndexChanged(int index) {
    Q_UNUSED(index);
    QString encoding = currentEncoding();
    emit encodingChanged(encoding);
}