import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ColumnLayout {
    id: root

    property alias currentModel: modelCombo.currentText
    property alias currentLanguage: langCombo.currentText

    GridLayout {
        columns: 2
        Layout.fillWidth: true

        Label { text: "Provider:" }
        ComboBox {
            id: providerCombo
            Layout.fillWidth: true
            model: ["Qwen (DashScope)"]
            enabled: false
        }

        Label { text: "Model:" }
        ComboBox {
            id: modelCombo
            Layout.fillWidth: true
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
            model: [
                { text: "Chinese (zh)", value: "zh" },
                { text: "English (en)", value: "en" },
                { text: "German (de)", value: "de" },
                { text: "Italian (it)", value: "it" },
                { text: "Portuguese (pt)", value: "pt" },
                { text: "Spanish (es)", value: "es" },
                { text: "Japanese (ja)", value: "ja" },
                { text: "Korean (ko)", value: "ko" },
                { text: "French (fr)", value: "fr" },
                { text: "Russian (ru)", value: "ru" }
            ]
            textRole: "text"
        }

        Label { text: "Region:" }
        ComboBox {
            id: regionCombo
            Layout.fillWidth: true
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
