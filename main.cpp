#include <QApplication>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QWidget>

#include "browser.h"

// Temporary window: one address bar + the Chromium page.
// The UI team will replace this file's layout with the real UI.
int main(int argc, char *argv[]) {
    // If a heavy website crashes the browser, remove the "//" below.
    // It turns off graphics-card use (slower, but often more stable).
    // qputenv("QTWEBENGINE_CHROMIUM_FLAGS", "--disable-gpu");

    QApplication app(argc, argv);

    QWidget window;
    window.resize(1280, 800);
    window.setWindowTitle("Test Browser");

    auto *layout = new QVBoxLayout(&window);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    auto *bar = new QLineEdit;
    bar->setPlaceholderText("Search or type a web address");
    bar->setClearButtonEnabled(true);
    bar->setStyleSheet("padding: 8px 12px; font-size: 15px;"
                       "border: none; border-bottom: 1px solid #bbb;");

    auto *browser = new Browser;

    layout->addWidget(bar);
    layout->addWidget(browser, 1);

    // Press Enter in the bar: open the site or search.
    QObject::connect(bar, &QLineEdit::returnPressed, browser,
                     [=]() { browser->navigate(bar->text()); });

    // Keep the bar and the window title in sync with the page.
    QObject::connect(browser, &Browser::urlChanged, bar, [=](const QUrl &u) {
        if (u.scheme() == "data" || u.isEmpty()) bar->clear();
        else bar->setText(u.toString());
    });
    QObject::connect(browser, &Browser::titleChanged, &window,
                     [&window](const QString &t) {
                         window.setWindowTitle(t.isEmpty() ? "Test Browser"
                                                           : t + " - Test Browser");
                     });

    // Usage: simple_browser [url]   (no url = show the home page)
    if (argc > 1) {
        browser->navigate(QString::fromLocal8Bit(argv[1]));
    } else {
        browser->goHome();
        bar->setFocus();
    }

    window.show();
    return app.exec();
}
