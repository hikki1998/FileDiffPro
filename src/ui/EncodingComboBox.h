#ifndef ENCODINGCOMBOBOX_H
#define ENCODINGCOMBOBOX_H

#include <QComboBox>
#include "../core/CodecManager.h"

class EncodingComboBox : public QComboBox {
    Q_OBJECT

public:
    explicit EncodingComboBox(QWidget* parent = nullptr);
    
    void setCurrentEncoding(const QString& encoding);
    QString currentEncoding() const;
    
    void setAutoDetectEnabled(bool enabled);
    bool isAutoDetectEnabled() const { return m_autoDetectEnabled; }

signals:
    void encodingChanged(const QString& encoding);

private slots:
    void onCurrentIndexChanged(int index);

private:
    void populateEncodings();
    
    bool m_autoDetectEnabled;
    CodecManager* m_codecManager;
};

#endif // ENCODINGCOMBOBOX_H