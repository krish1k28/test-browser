#pragma once
#include <QUrl>
#include <QWidget>

class QWebEngineView;
class QWebEngineProfile;

// A simple Chromium page. The UI team can use this as it is.
class Browser : public QWidget {
    Q_OBJECT
public:
    explicit Browser(QWidget *parent = nullptr);
    ~Browser() override;

public slots:
    void navigate(const QString &text);  // open a site OR search
    void goHome();
    void back();
    void forward();
    void reload();
    void stop();

signals:
    void urlChanged(const QUrl &url);
    void titleChanged(const QString &title);

private:
    QWebEngineProfile *m_profile = nullptr;
    QWebEngineView *m_view = nullptr;
};
