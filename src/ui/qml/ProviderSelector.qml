import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ColumnLayout {
    id: root

    property alias currentModel: modelCombo.currentText
    property string currentLanguage: {
        if (providerCombo.currentIndex === 1)
            return cozeLangCodes[cozeLangCombo.currentIndex] || "zh"
        return langCodes[langCombo.currentIndex] || "zh"
    }

    property var langCodes: ["zh", "en", "de", "it", "pt", "es", "ja", "ko", "fr", "ru"]
    property var langNames: [
        "Chinese (zh)", "English (en)", "German (de)", "Italian (it)",
        "Portuguese (pt)", "Spanish (es)", "Japanese (ja)", "Korean (ko)",
        "French (fr)", "Russian (ru)"
    ]

    property var cozeLangCodes: ["zh", "en", "ja", "es", "id", "pt"]
    property var cozeLangNames: [
        "Chinese (zh)", "English (en)", "Japanese (ja)",
        "Spanish (es)", "Indonesian (id)", "Portuguese (pt)"
    ]

    GridLayout {
        columns: 2
        Layout.fillWidth: true

        Label { text: "Provider:" }
        ComboBox {
            id: providerCombo
            Layout.fillWidth: true
            model: ["Qwen (DashScope)", "Coze"]
            onCurrentIndexChanged: {
                app.activeProvider = currentIndex
            }
        }

        Label {
            text: "Model:"
            visible: providerCombo.currentIndex === 0
        }
        ComboBox {
            id: modelCombo
            Layout.fillWidth: true
            visible: providerCombo.currentIndex === 0
            model: [
                "qwen3-tts-vc-2026-01-22",
                "qwen3-tts-vc-realtime-2026-01-15",
                "qwen3-tts-vc-realtime-2025-11-27",
                "qwen3.5-omni-plus-realtime",
                "qwen3.5-omni-flash-realtime"
            ]
        }

        Label { text: "Language:" }
        ComboBox {
            id: langCombo
            Layout.fillWidth: true
            visible: providerCombo.currentIndex === 0
            model: root.langNames
        }
        ComboBox {
            id: cozeLangCombo
            Layout.fillWidth: true
            visible: providerCombo.currentIndex === 1
            model: root.cozeLangNames
        }

        Label {
            text: "Region:"
            visible: providerCombo.currentIndex === 0
        }
        ComboBox {
            id: regionCombo
            Layout.fillWidth: true
            visible: providerCombo.currentIndex === 0
            model: [
                { text: "Beijing (China Mainland)", value: 0 },
                { text: "Singapore (International)", value: 1 }
            ]
            textRole: "text"
            currentIndex: config.region
            onActivated: {
                config.region = currentIndex
            }
        }
    }
}
