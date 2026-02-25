#include <QApplication>
#include <QWidget>
#include <QTextEdit>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QStringList>
#include <QSet>
#include <QGraphicsDropShadowEffect>
#include <QRegularExpression>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle("Word Counter Pro");
    window.resize(650, 600);

    // 🌙 Dark Gradient Background
    window.setStyleSheet(
        "QWidget {"
        "background: qlineargradient("
        "x1:0, y1:0, x2:1, y2:1,"
        "stop:0 #1e1e2f, stop:1 #2c3e50);"
        "}"
    );

    QVBoxLayout *mainLayout = new QVBoxLayout(&window);
    mainLayout->setSpacing(20);
    mainLayout->setContentsMargins(25,25,25,25);

    // Title
    QLabel *title = new QLabel("🌓 Word Counter Pro");
    title->setStyleSheet(
        "font-size: 28px;"
        "font-weight: bold;"
        "color: #ffffff;"
    );
    title->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(title);

    // Text Edit
    QTextEdit *textEdit = new QTextEdit();
    textEdit->setPlaceholderText("Type your text here...");
    textEdit->setStyleSheet(
        "QTextEdit {"
        "background: #2b2b3c;"
        "border-radius: 15px;"
        "padding: 15px;"
        "font-size: 16px;"
        "color: #ffffff;"
        "border: 1px solid #444;"
        "}"
    );
    mainLayout->addWidget(textEdit);

    // Button (design kept same)
    QPushButton *button = new QPushButton("Analyze Text");
    button->setStyleSheet(
        "QPushButton {"
        "background-color: #00cec9;"
        "color: #000000;"
        "border-radius: 12px;"
        "padding: 10px;"
        "font-size: 16px;"
        "font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "background-color: #00b894;"
        "}"
    );
    mainLayout->addWidget(button);

    // Result Card
    QWidget *card = new QWidget();
    card->setStyleSheet(
        "QWidget {"
        "background: #2b2b3c;"
        "border-radius: 20px;"
        "}"
    );

    QVBoxLayout *cardLayout = new QVBoxLayout(card);
    cardLayout->setSpacing(15);
    cardLayout->setContentsMargins(20,20,20,20);

    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect();
    shadow->setBlurRadius(30);
    shadow->setOffset(0, 8);
    card->setGraphicsEffect(shadow);

    QLabel *wordLabel = new QLabel("Words: 0");
    QLabel *charLabel = new QLabel("Characters: 0");
    QLabel *uniqueLabel = new QLabel("Unique Words: 0");

    wordLabel->setStyleSheet(
        "background:#0984e3;"
        "color:white;"
        "padding:12px;"
        "border-radius:12px;"
        "font-size:16px;"
    );

    charLabel->setStyleSheet(
        "background:#6c5ce7;"
        "color:white;"
        "padding:12px;"
        "border-radius:12px;"
        "font-size:16px;"
    );

    uniqueLabel->setStyleSheet(
        "background:#e84393;"
        "color:white;"
        "padding:12px;"
        "border-radius:12px;"
        "font-size:16px;"
    );

    cardLayout->addWidget(wordLabel);
    cardLayout->addWidget(charLabel);
    cardLayout->addWidget(uniqueLabel);

    mainLayout->addWidget(card);

    // 🔥 LIVE TEXT COUNTING (Only logic change)
    QObject::connect(textEdit, &QTextEdit::textChanged, [&]() {

        QString text = textEdit->toPlainText();
        int characters = text.length();

        QStringList words = text.split(QRegularExpression("\\s+"), Qt::SkipEmptyParts);
        int wordCount = words.count();

        QSet<QString> uniqueWords;
        for (const QString &word : words) {
            uniqueWords.insert(word.toLower());
        }

        wordLabel->setText("Words: " + QString::number(wordCount));
        charLabel->setText("Characters: " + QString::number(characters));
        uniqueLabel->setText("Unique Words: " + QString::number(uniqueWords.size()));
    });

    window.show();
    return app.exec();
}