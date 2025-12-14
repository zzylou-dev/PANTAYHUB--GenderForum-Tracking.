#include "mainwindow.h"
#include "ui_Mainwindow.h"
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QDateTime>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::Mainwindow) {

    ui->setupUi(this);


    ui->tableWidget->setColumnCount(7);
    ui->tableWidget->setHorizontalHeaderLabels(
        {"ID", "Name", "Type", "Message", "Severity", "Date", "Status"}
        );


    ui->dateEdit->setDateTime(QDateTime::currentDateTime());


    ui->btnLogout->setEnabled(false);
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::on_btnPostComplaint_clicked() {
    if (ui->textEditMessage->toPlainText().isEmpty()) {
        QMessageBox::warning(this, "Error", "Walang laman ang mensahe!");
        return;
    }

    QString postName = ui->lineEditName->text();
    QString message = ui->textEditMessage->toPlainText();
    QString severity = ui->severityBox->currentText();
    bool isAnonymous = ui->anonCheck->isChecked();

    forumManager.addPost(postName, "Complaint", message, severity, isAnonymous);
    updateTable();

    QMessageBox::information(this, "Success", "Naipasa ang reklamo!");
    ui->textEditMessage->clear();
}

void MainWindow::on_btnPostEncouragement_clicked() {
    if (ui->textEditMessage->toPlainText().isEmpty()) {
        QMessageBox::warning(this, "Error", "Walang laman ang mensahe!");
        return;
    }

    QString postName = ui->lineEditName->text();
    QString message = ui->textEditMessage->toPlainText();
    bool isAnonymous = ui->anonCheck->isChecked();


    forumManager.addPost(postName, "Encouragement", message, "N/A", isAnonymous);
    updateTable();

    QMessageBox::information(this, "Success", "Naipasa ang paunang hudyat!");
    ui->textEditMessage->clear();
}

void MainWindow::on_btnQueueProcess_clicked() {
    if (forumManager.isComplaintQueueEmpty()) {
        QMessageBox::information(this,
                                 "Walang Laman ang Pila",
                                 "Walang mga reklamo na kailangang iproseso!");
        return;
    }

    int postIdToProcess = forumManager.getNextComplaintToProcess();
    forumManager.markPostAsProcessed(postIdToProcess);
    updateTable();

    QMessageBox::information(this,
                             "Processed",
                             QString("Na-proseso na ang reklamo na may ID: %1").arg(postIdToProcess));
}

void MainWindow::on_btnSignup_clicked() {
    QString username = ui->lineEditName->text();
    if (username.isEmpty()) {
        QMessageBox::warning(this, "Error", "Pumili ng username!");
        return;
    }

    if (forumManager.signupUser(username)) {
        QMessageBox::information(this, "Success", "Naka-signup na! Maaari ka nang mag-login.");
    } else {
        QMessageBox::warning(this, "Error", "Mayroon nang ganitong username!");
    }
}

void MainWindow::on_btnLogin_clicked() {
    QString username = ui->lineEditName->text();
    if (username.isEmpty()) {
        QMessageBox::warning(this, "Error", "Ilagay ang username!");
        return;
    }

    if (forumManager.loginUser(username)) {
        QMessageBox::information(this, "Success", QString("Mabuhay, %1!").arg(username));
        ui->btnLogin->setEnabled(false);
        ui->btnSignup->setEnabled(false);
        ui->btnLogout->setEnabled(true);
    } else {
        QMessageBox::warning(this, "Error", "Hindi makita ang username — mag-signup muna!");
    }
}

void MainWindow::on_btnLogout_clicked() {
    forumManager.logoutUser();
    QMessageBox::information(this, "Success", "Naka-logout na!");
    ui->btnLogin->setEnabled(true);
    ui->btnSignup->setEnabled(true);
    ui->btnLogout->setEnabled(false);
}

void MainWindow::updateTable() {
    QList<ForumPost*> allPosts = forumManager.getAllPosts();
    ui->tableWidget->setRowCount(allPosts.size());

    for (int i = 0; i < allPosts.size(); i++) {
        ForumPost* post = allPosts[i];
        ui->tableWidget->setItem(i, 0, new QTableWidgetItem(QString::number(post->id)));
        ui->tableWidget->setItem(i, 1, new QTableWidgetItem(post->anonymous ? "Anonymous" : post->name));
        ui->tableWidget->setItem(i, 2, new QTableWidgetItem(post->type));
        ui->tableWidget->setItem(i, 3, new QTableWidgetItem(post->message));
        ui->tableWidget->setItem(i, 4, new QTableWidgetItem(post->severity));
        ui->tableWidget->setItem(i, 5, new QTableWidgetItem(post->date.toString("yyyy-MM-dd hh:mm:ss")));
        ui->tableWidget->setItem(i, 6, new QTableWidgetItem(post->status));
    }

    ui->tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
}

void MainWindow::on_btnSearch_clicked(){
    QString searchText = ui->lineEditSearch->text().trimmed().toLower();


    if (searchText.isEmpty()) {
        updateTable();
        QMessageBox::information(this, "Search", "Ipinalabas ang lahat ng post.");
        return;
    }


    QList<ForumPost*> allPosts = forumManager.getAllPosts();
    ui->tableWidget->setRowCount(0); // Clear existing rows

    int matchCount = 0;


    for (ForumPost* post : allPosts) {

        QString postId = QString::number(post->id).toLower();
        QString postName = (post->anonymous ? "Anonymous" : post->name).toLower();
        QString postType = post->type.toLower();
        QString postMessage = post->message.toLower();
        QString postSeverity = post->severity.toLower();
        QString postDate = post->date.toString("yyyy-MM-dd hh:mm:ss").toLower();
        QString postStatus = post->status.toLower();


        if (postId.contains(searchText) ||
            postName.contains(searchText) ||
            postType.contains(searchText) ||
            postMessage.contains(searchText) ||
            postSeverity.contains(searchText) ||
            postDate.contains(searchText) ||
            postStatus.contains(searchText)) {


            int row = ui->tableWidget->rowCount();
            ui->tableWidget->insertRow(row);

            ui->tableWidget->setItem(row, 0, new QTableWidgetItem(QString::number(post->id)));
            ui->tableWidget->setItem(row, 1, new QTableWidgetItem(post->anonymous ? "Anonymous" : post->name));
            ui->tableWidget->setItem(row, 2, new QTableWidgetItem(post->type));
            ui->tableWidget->setItem(row, 3, new QTableWidgetItem(post->message));
            ui->tableWidget->setItem(row, 4, new QTableWidgetItem(post->severity));
            ui->tableWidget->setItem(row, 5, new QTableWidgetItem(post->date.toString("yyyy-MM-dd hh:mm:ss")));
            ui->tableWidget->setItem(row, 6, new QTableWidgetItem(post->status));

            matchCount++;
        }
    }


    QMessageBox::information(this, "Search Results",
                             QString("Natagpuan ang %1 na katugmang post.").arg(matchCount));


    ui->tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
}

void MainWindow::on_btnSave_clicked() {

    QString filePath = QFileDialog::getSaveFileName(
        this,
        "I-save ang Mga Post",
        "",
        "CSV Files (.csv);;All Files ()"
    );

    if (filePath.isEmpty()) return;

    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Error", "Hindi ma-open ang file para i-save!");
        return;
    }

    QTextStream out(&file);

    out << "ID,Name,Type,Message,Severity,Date,Status,Anonymous\n";

    QList<ForumPost*> allPosts = forumManager.getAllPosts();
    for (ForumPost* post : allPosts) {

        out << post->id << ","
            << post->name.replace(",", "\\,") << ","
            << post->type << ","
            << post->message.replace(",", "\\,") << ","
            << post->severity << ","
            << post->date.toString("yyyy-MM-dd hh:mm:ss") << ","
            << post->status << ","
            << (post->anonymous ? "1" : "0") << "\n";
    }

    file.close();
    QMessageBox::information(this, "Success", "Mga post ay na-save na!");
}

void MainWindow::on_btnLoad_clicked() {

    QString filePath = QFileDialog::getOpenFileName(
        this,
        "I-load ang Mga Post",
        "",
        "CSV Files (.csv);;All Files ()"
    );

    if (filePath.isEmpty()) return;
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Error", "Hindi ma-open ang file para i-load!");
        return;
    }


    QMessageBox::StandardButton reply = QMessageBox::question(
        this,
        "Bakitatanong",
        "Palitan ang kasalukuyang mga post? (Ang lahat ng hindi na-save na pagbabago ay mawawala)",
        QMessageBox::Yes | QMessageBox::No
    );
    if (reply == QMessageBox::Yes) {
        forumManager.clearAllPosts();
    }

    QTextStream in(&file);
    QString header = in.readLine();
    Q_UNUSED(header);

    ForumPost* loadedPost = nullptr;
    while (!in.atEnd()) {
        QString line = in.readLine();
        QStringList parts = line.split(",", Qt::SkipEmptyParts);

        loadedPost = new ForumPost();

        if (parts.size() != 8) {
            delete loadedPost;
            loadedPost = nullptr;
            continue;
        }

        loadedPost->id = parts[0].toInt();
        loadedPost->name = parts[1].replace("\\,", ",");
        loadedPost->type = parts[2];
        loadedPost->message = parts[3].replace("\\,", ",");
        loadedPost->severity = parts[4];
        loadedPost->date = QDateTime::fromString(parts[5], "yyyy-MM-dd hh:mm:ss");
        loadedPost->status = parts[6];
        loadedPost->anonymous = (parts[7] == "1");

        forumManager.addLoadedPost(loadedPost);
        loadedPost = nullptr;
    }

    file.close();
    updateTable();
    QMessageBox::information(this, "Success", "Mga post ay na-load na!");
}
