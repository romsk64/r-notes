#начни тут создавать приложение с умными заметками

import PyQt5.QtWidgets
import PyQt5.QtGui
import PyQt5.QtCore
import json
import os



app = PyQt5.QtWidgets.QApplication([])

# главное окно
mw = PyQt5.QtWidgets.QWidget()
mw.resize(1000, 200)
mw.setWindowTitle("Умные заметки")

# константы
NOTES_DATA_FILE: str = "notes_data.json"
NOTES_DATA_FILE_TMP: str = "notes_data_tmp.json"

# в целом интерфейс
# виджеты
nvbox_leftPart = PyQt5.QtWidgets.QVBoxLayout() # лейаут с вводом текста
nvbox_rightPart = PyQt5.QtWidgets.QVBoxLayout() # лейаут с кнопками
nhbox_center = PyQt5.QtWidgets.QHBoxLayout() # главный лейаут
nvbox_rvbox_noteList = PyQt5.QtWidgets.QVBoxLayout() # лейаут для списка заметок
nhbox_rvbox_noteButtons = PyQt5.QtWidgets.QHBoxLayout() # лейаут для кнопок создания и удалениия заметки
nhbox_rvbox_noteSavingButton = PyQt5.QtWidgets.QHBoxLayout() # лейаут чисто для кнопки сохранения заметки
nvbox_rvbox_tagList = PyQt5.QtWidgets.QVBoxLayout() # лейаут для списка тегов
nhbox_rvbox_tagButtons = PyQt5.QtWidgets.QHBoxLayout() # лейаут для кнопок работы с тегами
nhbox_rvbox_tagNoteFindingByTagButton = PyQt5.QtWidgets.QHBoxLayout() # лейаут чисто для кнопк поиска заметк по тегу

nlb_notesList = PyQt5.QtWidgets.QLabel("Список заметок")
nlb_tagsList = PyQt5.QtWidgets.QLabel("Список тегов")
nlw_notesList = PyQt5.QtWidgets.QListWidget()
nlw_tagsList = PyQt5.QtWidgets.QListWidget()
nte_noteEditor = PyQt5.QtWidgets.QTextEdit()
nte_noteEditor.setTabStopDistance(16)
nte_noteEditor.setFont(PyQt5.QtGui.QFont("Verdana", 8))
nle_tagNameEditor = PyQt5.QtWidgets.QLineEdit("Введите тег...")
npb_createNote = PyQt5.QtWidgets.QPushButton("Создать заметку")
npb_deleteNote = PyQt5.QtWidgets.QPushButton("Удалить заметку")
npb_saveNote = PyQt5.QtWidgets.QPushButton("Сохранить заметку")
npb_addTagToNote = PyQt5.QtWidgets.QPushButton("Добавить к заметке")
npb_deleteTagFromNote = PyQt5.QtWidgets.QPushButton("Открепить от заметки")
npb_findNotesByTag = PyQt5.QtWidgets.QPushButton("Искать заметки по тегу")

# привязка виджетов к лейаутам
nvbox_rvbox_noteList.addWidget(nlb_notesList)
nvbox_rvbox_noteList.addWidget(nlw_notesList)

nhbox_rvbox_noteButtons.addWidget(npb_createNote)
nhbox_rvbox_noteButtons.addWidget(npb_deleteNote)

nhbox_rvbox_noteSavingButton.addWidget(npb_saveNote)

nvbox_rvbox_tagList.addWidget(nlb_tagsList)
nvbox_rvbox_tagList.addWidget(nlw_tagsList)
nvbox_rvbox_tagList.addWidget(nle_tagNameEditor)

nhbox_rvbox_tagButtons.addWidget(npb_addTagToNote)
nhbox_rvbox_tagButtons.addWidget(npb_deleteTagFromNote)

nhbox_rvbox_tagNoteFindingByTagButton.addWidget(npb_findNotesByTag)

nvbox_leftPart.addWidget(nte_noteEditor)

nvbox_rightPart.addLayout(nvbox_rvbox_noteList)
nvbox_rightPart.addLayout(nhbox_rvbox_noteButtons)
nvbox_rightPart.addLayout(nhbox_rvbox_noteSavingButton)
nvbox_rightPart.addLayout(nvbox_rvbox_tagList)
nvbox_rightPart.addLayout(nhbox_rvbox_tagButtons)
nvbox_rightPart.addLayout(nhbox_rvbox_tagNoteFindingByTagButton)
nhbox_center.addLayout(nvbox_leftPart)
nhbox_center.addLayout(nvbox_rightPart)


# логика
# работа с текстом заметки
def add_note():
    note_name, ok = PyQt5.QtWidgets.QInputDialog.getText(
        mw, "Добавить заметку", "Названиие заметки"
    )

    if ok and note_name != "":
        notes[note_name] = {
            "text": "",
            "tags": []
        }

        nlw_notesList.addItem(note_name)
        nlw_tagsList.addItems(notes[note_name]["tags"])
        print(notes)

# получение текста из заметки с выделенным названиием
# и отображение этого текста в поле редактирования
def show_note():
    key = nlw_notesList.selectedItems()[0].text()
    print(key)

    nte_noteEditor.setText(notes[key]["text"])
    nlw_tagsList.clear()
    nlw_tagsList.addItems(notes[key]["tags"])

# сохранение заметки
def save_note():
    if nlw_notesList.selectedItems():
        key = nlw_notesList.selectedItems()[0].text()
        notes[key]["text"] = nte_noteEditor.toPlainText()

        with open(NOTES_DATA_FILE, "w", encoding = "utf8") as file:
            json.dump(
                notes,
                file,
                sort_keys = True,
                ensure_ascii = False
            )

            print(notes)
    else:
        print("Заметка для сохранения не выбрана")

# функция для удаления заметки
def del_note():
    if nlw_notesList.selectedItems():
        key = nlw_notesList.selectedItems()[0].text()
        del notes[key]

        nlw_notesList.clear()
        nlw_tagsList.clear()
        nte_noteEditor.clear()

        nlw_notesList.addItems(notes)
        with open(NOTES_DATA_FILE, "w", encoding = "utf8") as file:
            json.dump(
                notes,
                file,
                sort_keys = True,
                ensure_ascii = False
            )

            print(notes)
    else:
        print("Заметка для удаления не выбрана")

# работа с тегами
# добавление тега
def add_tag():
    if nlw_notesList.selectedItems():
        key = nlw_notesList.selectedItems()[0].text()
        tag = nle_tagNameEditor.text()

        if not tag in notes[key]["tags"]:
            notes[key]["tags"].append(tag)

            nlw_tagsList.addItem(tag)
            nle_tagNameEditor.clear()

            with open(NOTES_DATA_FILE, "w", encoding = "utf8") as file:
                json.dump(
                    notes,
                    file,
                    sort_keys = True,
                    ensure_ascii = False
                )

                print(notes)
    else:
        print("Заметка для добавления тега не выбрана!")

# удаление заметки
def del_tag():
    if nlw_notesList.selectedItems():
        key = nlw_notesList.selectedItems()[0].text()
        tag = nlw_tagsList.selectedItems()[0].text()

        notes[key]["tags"].remove(tag)

        nlw_tagsList.clear()
        nlw_tagsList.addItems(notes[key]["tags"])

        with open(NOTES_DATA_FILE, "w", encoding = "utf8") as file:
            json.dump(
                notes,
                file,
                sort_keys = True,
                ensure_ascii = False
            )

            print(notes)
    else:
        print("Тег для удаления не выбран!")

# поиск заметки
def find_tag():
    print(npb_findNotesByTag.text())

    tag = nle_tagNameEditor.text()

    if npb_findNotesByTag.text() == "Искать заметки по тегу" and tag:
        print(tag)

        # тут будут храниться заметки с выделенным тегом
        notes_filtered = dict()

        for note in notes:
            if tag in notes[note]["tags"]:
                notes_filtered[note] = notes[note]

        npb_findNotesByTag.setText("Сбросить поиск")
        nlw_notesList.clear()
        nlw_tagsList.clear()

        nlw_notesList.addItems(notes_filtered)
        print(npb_findNotesByTag.text())

    elif npb_findNotesByTag.text() == "Сбросить поиск":
        nle_tagNameEditor.clear()
        nlw_notesList.clear()
        nlw_tagsList.clear()

        nlw_notesList.addItems(notes)

        npb_findNotesByTag.setText("Искать заметки по тегу")
        print(npb_findNotesByTag.text())

    else:
        print("Я тупой")
        pass


npb_createNote.clicked.connect(add_note)
npb_deleteNote.clicked.connect(del_note)
npb_saveNote.clicked.connect(save_note)

npb_addTagToNote.clicked.connect(add_tag)
npb_deleteTagFromNote.clicked.connect(del_tag)
npb_findNotesByTag.clicked.connect(find_tag)

nlw_notesList.itemDoubleClicked.connect(show_note)

mw.setLayout(nhbox_center)
mw.show()

# update_ui()
if not os.path.isfile(NOTES_DATA_FILE):
    with open(NOTES_DATA_FILE, "w", encoding = "utf8") as file:
        file.write("{}")
    del file

with open(NOTES_DATA_FILE, "r", encoding = "utf8") as file:
    notes = json.load(file)
del file

nlw_notesList.addItems(notes)

app.exec_()