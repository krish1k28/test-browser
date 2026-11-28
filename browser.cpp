#include "browser.h"

#include <QRegularExpression>
#include <QVBoxLayout>
#include <QWebEnginePage>
#include <QWebEngineProfile>
#include <QWebEngineView>

// The search engine. To change it, change only this line.
static const char *kSearchUrl = "https://duckduckgo.com/?q=";

static const char *kHomeHtml = R"HTML(
<!DOCTYPE html>
<html>
<head>
<meta charset="utf-8">
<title>Test Browser</title>
<style>
  html, body { height: 100%; margin: 0; }
  body {
    display: flex;
    align-items: center;
    justify-content: center;
    background: linear-gradient(135deg, #0b1f4b, #0f8b8d, #6a3fa0, #e84a9a);
    font-family: "Segoe UI", Arial, sans-serif;
  }
  h1 { color: white; font-size: 64px; font-weight: 600; }
</style>
</head>
<body><h1>Test Browser</h1></body>
</html>
)HTML";

Browser::Browser(QWidget *parent) : QWidget(parent) {
    // Own profile, saved on disk, so cookies and logins are kept.
    m_profile = new QWebEngineProfile("TestBrowser");
    m_profile->setPersistentCookiesPolicy(
        QWebEngineProfile::ForcePersistentCookies);

    // Remove the "QtWebEngine/x" part from the user agent.
    QString ua = m_profile->httpUserAgent();
    ua.remove(QRegularExpression("QtWebEngine/[0-9.]+ ?"));
    m_profile->setHttpUserAgent(ua);

    m_view = new QWebEngineView(this);
    m_view->setPage(new QWebEnginePage(m_profile, m_view));

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(m_view);

    connect(m_view, &QWebEngineView::urlChanged, this, [this](const QUrl &u) {
        // The home page is not a real address, so show an empty bar.
        if (u.scheme() == "data" || u.scheme() == "about")
            emit urlChanged(QUrl());
        else
            emit urlChanged(u);
    });
    connect(m_view, &QWebEngineView::titleChanged, this,
            [this](const QString &t) {
                // The home page title is not needed in the window title.
                if (t.startsWith("data:")) emit titleChanged(QString());
                else emit titleChanged(t);
            });
}

Browser::~Browser() {
    // The page must be deleted before the profile.
    delete m_view;
    m_view = nullptr;
    delete m_profile;
    m_profile = nullptr;
}

void Browser::navigate(const QString &input) {
    const QString text = input.trimmed();
    if (text.isEmpty()) return;

    const bool hasSpace = text.contains(' ');
    const bool hasScheme = text.contains("://");
    const bool looksLikeSite = text.contains('.') && !hasSpace;

    if (hasScheme && !hasSpace) {
        m_view->load(QUrl(text));
    } else if (looksLikeSite) {
        m_view->load(QUrl::fromUserInput(text));  // adds https:// if missing
    } else {
        const QString q = QString::fromUtf8(QUrl::toPercentEncoding(text));
        m_view->load(QUrl(QString::fromUtf8(kSearchUrl) + q));
    }
}

void Browser::goHome() { m_view->setHtml(QString::fromUtf8(kHomeHtml)); }
void Browser::back()    { m_view->back(); }
void Browser::forward() { m_view->forward(); }
void Browser::reload()  { m_view->reload(); }
void Browser::stop()    { m_view->stop(); }
