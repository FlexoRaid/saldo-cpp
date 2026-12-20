import sys
from pathlib import Path
from PyQt6.QtCore import QUrl
from PyQt6.QtWidgets import QApplication
from PyQt6.QtWebEngineWidgets import QWebEngineView

app = QApplication(sys.argv)
app.setDesktopFileName("saldo")

view = QWebEngineView()
view.setWindowTitle("Saldo")
view.resize(1280, 820)
html_path = Path(__file__).with_name("saldo_6.html").resolve()
view.load(QUrl.fromLocalFile(str(html_path)))
view.show()

sys.exit(app.exec())