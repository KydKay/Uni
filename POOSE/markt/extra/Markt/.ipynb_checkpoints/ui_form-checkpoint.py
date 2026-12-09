# -*- coding: utf-8 -*-

################################################################################
## Form generated from reading UI file 'form.ui'
##
## Created by: Qt User Interface Compiler version 6.9.1
##
## WARNING! All changes made in this file will be lost when recompiling UI file!
################################################################################

from PySide6.QtCore import (QCoreApplication, QDate, QDateTime, QLocale,
    QMetaObject, QObject, QPoint, QRect,
    QSize, QTime, QUrl, Qt)
from PySide6.QtGui import (QBrush, QColor, QConicalGradient, QCursor,
    QFont, QFontDatabase, QGradient, QIcon,
    QImage, QKeySequence, QLinearGradient, QPainter,
    QPalette, QPixmap, QRadialGradient, QTransform)
from PySide6.QtWidgets import (QApplication, QFormLayout, QHBoxLayout, QLabel,
    QLineEdit, QListWidget, QListWidgetItem, QPushButton,
    QSizePolicy, QSpacerItem, QTabWidget, QTextEdit,
    QWidget)

class Ui_Widget(object):
    def setupUi(self, Widget):
        if not Widget.objectName():
            Widget.setObjectName(u"Widget")
        Widget.resize(1268, 785)
        font = QFont()
        font.setPointSize(20)
        Widget.setFont(font)
        self.tabWidget = QTabWidget(Widget)
        self.tabWidget.setObjectName(u"tabWidget")
        self.tabWidget.setGeometry(QRect(20, 20, 801, 511))
        self.tab_markt = QWidget()
        self.tab_markt.setObjectName(u"tab_markt")
        self.horizontalLayoutWidget = QWidget(self.tab_markt)
        self.horizontalLayoutWidget.setObjectName(u"horizontalLayoutWidget")
        self.horizontalLayoutWidget.setGeometry(QRect(260, 20, 491, 321))
        self.horizontalLayout = QHBoxLayout(self.horizontalLayoutWidget)
        self.horizontalLayout.setObjectName(u"horizontalLayout")
        self.horizontalLayout.setContentsMargins(0, 0, 0, 0)
        self.list_dinge = QListWidget(self.horizontalLayoutWidget)
        self.list_dinge.setObjectName(u"list_dinge")
        self.list_dinge.setFont(font)

        self.horizontalLayout.addWidget(self.list_dinge)

        self.horizontalLayoutWidget_2 = QWidget(self.tab_markt)
        self.horizontalLayoutWidget_2.setObjectName(u"horizontalLayoutWidget_2")
        self.horizontalLayoutWidget_2.setGeometry(QRect(260, 350, 491, 80))
        self.horizontalLayout_4 = QHBoxLayout(self.horizontalLayoutWidget_2)
        self.horizontalLayout_4.setObjectName(u"horizontalLayout_4")
        self.horizontalLayout_4.setContentsMargins(0, 0, 0, 0)
        self.horizontalSpacer_2 = QSpacerItem(40, 20, QSizePolicy.Policy.Expanding, QSizePolicy.Policy.Minimum)

        self.horizontalLayout_4.addItem(self.horizontalSpacer_2)

        self.button_buy = QPushButton(self.horizontalLayoutWidget_2)
        self.button_buy.setObjectName(u"button_buy")
        self.button_buy.setFont(font)

        self.horizontalLayout_4.addWidget(self.button_buy)

        self.horizontalSpacer = QSpacerItem(40, 20, QSizePolicy.Policy.Expanding, QSizePolicy.Policy.Minimum)

        self.horizontalLayout_4.addItem(self.horizontalSpacer)

        self.button_sell = QPushButton(self.horizontalLayoutWidget_2)
        self.button_sell.setObjectName(u"button_sell")
        self.button_sell.setFont(font)

        self.horizontalLayout_4.addWidget(self.button_sell)

        self.horizontalSpacer_3 = QSpacerItem(40, 20, QSizePolicy.Policy.Expanding, QSizePolicy.Policy.Minimum)

        self.horizontalLayout_4.addItem(self.horizontalSpacer_3)

        self.button_refresh = QPushButton(self.tab_markt)
        self.button_refresh.setObjectName(u"button_refresh")
        self.button_refresh.setGeometry(QRect(10, 20, 219, 39))
        self.button_refresh.setFont(font)
        self.money = QLabel(self.tab_markt)
        self.money.setObjectName(u"money")
        self.money.setGeometry(QRect(10, 60, 219, 31))
        self.money.setFont(font)
        self.listWidget_inv = QListWidget(self.tab_markt)
        self.listWidget_inv.setObjectName(u"listWidget_inv")
        self.listWidget_inv.setEnabled(False)
        self.listWidget_inv.setGeometry(QRect(10, 90, 221, 371))
        self.tabWidget.addTab(self.tab_markt, "")
        self.tab_account = QWidget()
        self.tab_account.setObjectName(u"tab_account")
        self.formLayoutWidget = QWidget(self.tab_account)
        self.formLayoutWidget.setObjectName(u"formLayoutWidget")
        self.formLayoutWidget.setGeometry(QRect(140, 130, 489, 189))
        self.formLayout = QFormLayout(self.formLayoutWidget)
        self.formLayout.setObjectName(u"formLayout")
        self.formLayout.setContentsMargins(0, 0, 0, 0)
        self.label = QLabel(self.formLayoutWidget)
        self.label.setObjectName(u"label")
        self.label.setFont(font)

        self.formLayout.setWidget(0, QFormLayout.ItemRole.LabelRole, self.label)

        self.lineEdit_name = QLineEdit(self.formLayoutWidget)
        self.lineEdit_name.setObjectName(u"lineEdit_name")
        self.lineEdit_name.setFont(font)

        self.formLayout.setWidget(0, QFormLayout.ItemRole.FieldRole, self.lineEdit_name)

        self.label_2 = QLabel(self.formLayoutWidget)
        self.label_2.setObjectName(u"label_2")
        self.label_2.setFont(font)

        self.formLayout.setWidget(1, QFormLayout.ItemRole.LabelRole, self.label_2)

        self.lineEdit_password = QLineEdit(self.formLayoutWidget)
        self.lineEdit_password.setObjectName(u"lineEdit_password")
        font1 = QFont()
        font1.setFamilies([u"Ubuntu"])
        font1.setPointSize(20)
        font1.setBold(False)
        self.lineEdit_password.setFont(font1)
        self.lineEdit_password.setCursor(QCursor(Qt.CursorShape.BusyCursor))

        self.formLayout.setWidget(1, QFormLayout.ItemRole.FieldRole, self.lineEdit_password)

        self.horizontalLayout_5 = QHBoxLayout()
        self.horizontalLayout_5.setObjectName(u"horizontalLayout_5")
        self.button_login = QPushButton(self.formLayoutWidget)
        self.button_login.setObjectName(u"button_login")
        self.button_login.setFont(font)

        self.horizontalLayout_5.addWidget(self.button_login)

        self.button_register = QPushButton(self.formLayoutWidget)
        self.button_register.setObjectName(u"button_register")
        self.button_register.setFont(font)

        self.horizontalLayout_5.addWidget(self.button_register)


        self.formLayout.setLayout(2, QFormLayout.ItemRole.FieldRole, self.horizontalLayout_5)

        self.label_nameanzeigen = QLabel(self.tab_account)
        self.label_nameanzeigen.setObjectName(u"label_nameanzeigen")
        self.label_nameanzeigen.setGeometry(QRect(270, 50, 361, 51))
        self.label_nameanzeigen.setFont(font)
        self.tabWidget.addTab(self.tab_account, "")
        self.textEdit_terminal = QTextEdit(Widget)
        self.textEdit_terminal.setObjectName(u"textEdit_terminal")
        self.textEdit_terminal.setGeometry(QRect(20, 530, 801, 161))
        self.textEdit_terminal.setFont(font)
        self.textEdit_terminal.setReadOnly(True)
        self.textEdit_terminal_2 = QTextEdit(Widget)
        self.textEdit_terminal_2.setObjectName(u"textEdit_terminal_2")
        self.textEdit_terminal_2.setGeometry(QRect(820, 40, 311, 591))
        self.textEdit_terminal_2.setFont(font)
        self.textEdit_terminal_2.setReadOnly(True)
        self.lineEdit_chat = QLineEdit(Widget)
        self.lineEdit_chat.setObjectName(u"lineEdit_chat")
        self.lineEdit_chat.setGeometry(QRect(820, 630, 241, 61))
        self.pushButton_send = QPushButton(Widget)
        self.pushButton_send.setObjectName(u"pushButton_send")
        self.pushButton_send.setGeometry(QRect(1060, 630, 71, 61))

        self.retranslateUi(Widget)

        self.tabWidget.setCurrentIndex(0)


        QMetaObject.connectSlotsByName(Widget)
    # setupUi

    def retranslateUi(self, Widget):
        Widget.setWindowTitle(QCoreApplication.translate("Widget", u"Widget", None))
        self.button_buy.setText(QCoreApplication.translate("Widget", u"Buy", None))
        self.button_sell.setText(QCoreApplication.translate("Widget", u"Sell", None))
        self.button_refresh.setText(QCoreApplication.translate("Widget", u"Refresh", None))
        self.money.setText(QCoreApplication.translate("Widget", u"Money: ------", None))
        self.tabWidget.setTabText(self.tabWidget.indexOf(self.tab_markt), QCoreApplication.translate("Widget", u"Markt", None))
        self.label.setText(QCoreApplication.translate("Widget", u"Name:", None))
        self.label_2.setText(QCoreApplication.translate("Widget", u"Password:", None))
        self.button_login.setText(QCoreApplication.translate("Widget", u"Login", None))
        self.button_register.setText(QCoreApplication.translate("Widget", u"Register", None))
        self.label_nameanzeigen.setText("")
        self.tabWidget.setTabText(self.tabWidget.indexOf(self.tab_account), QCoreApplication.translate("Widget", u"Account", None))
        self.pushButton_send.setText(QCoreApplication.translate("Widget", u"Send", None))
#if QT_CONFIG(shortcut)
        self.pushButton_send.setShortcut(QCoreApplication.translate("Widget", u"Return", None))
#endif // QT_CONFIG(shortcut)
    # retranslateUi

