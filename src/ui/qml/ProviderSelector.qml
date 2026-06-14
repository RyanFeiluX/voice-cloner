import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ColumnLayout {
    id: root

    property alias currentModel: modelCombo.currentText
    property string currentLanguage: {
        if (providerCombo.currentIndex === 1)
            return cozeLangCodes[cozeLangCombo.currentIndex] || "zh"
        if (providerCombo.currentIndex === 2)
            return cosyvoiceLangCodes[cosyvoiceLangCombo.currentIndex] || "zh"
        return langCodes[langCombo.currentIndex] || "zh"
    }

    property var langCodes: ["zh", "en", "de", "it", "pt", "es", "ja", "ko", "fr", "ru"]
    property var langNames: [
        qsTr("Chinese (zh)"), qsTr("English (en)"), qsTr("German (de)"), qsTr("Italian (it)"),
        qsTr("Portuguese (pt)"), qsTr("Spanish (es)"), qsTr("Japanese (ja)"), qsTr("Korean (ko)"),
        qsTr("French (fr)"), qsTr("Russian (ru)")
    ]

    property var cozeLangCodes: ["zh", "en", "ja", "es", "id", "pt"]
    property var cozeLangNames: [
        qsTr("Chinese (zh)"), qsTr("English (en)"), qsTr("Japanese (ja)"),
        qsTr("Spanish (es)"), qsTr("Indonesian (id)"), qsTr("Portuguese (pt)")
    ]

    property var cosyvoiceLangCodes: ["zh", "en", "fr", "de", "ja", "ko", "ru", "pt", "th", "id", "vi"]
    property var cosyvoiceLangNames: [
        qsTr("Chinese (zh)"), qsTr("English (en)"), qsTr("French (fr)"), qsTr("German (de)"),
        qsTr("Japanese (ja)"), qsTr("Korean (ko)"), qsTr("Russian (ru)"), qsTr("Portuguese (pt)"),
        qsTr("Thai (th)"), qsTr("Indonesian (id)"), qsTr("Vietnamese (vi)")
    ]

    property var qwenModels: [
        qsTr("qwen3-tts-vc-2026-01-22"),
        qsTr("qwen3-tts-vc-realtime-2026-01-15"),
        qsTr("qwen3-tts-vc-realtime-2025-11-27"),
        qsTr("qwen3.5-omni-plus-realtime"),
        qsTr("qwen3.5-omni-flash-realtime")
    ]
    property var cosyvoiceModels: [
        qsTr("cosyvoice-v3.5-plus"),
        qsTr("cosyvoice-v3.5-flash"),
        qsTr("cosyvoice-v3-plus"),
        qsTr("cosyvoice-v3-flash")
    ]

    GridLayout {
        columns: 2
        Layout.fillWidth: true

        Label { text: qsTr("Provider:") }
        ComboBox {
            id: providerCombo
            Layout.fillWidth: true
            model: [qsTr("Qwen (DashScope)"), qsTr("Volcengine (Coze)"), qsTr("CosyVoice (DashScope)")]
            onCurrentIndexChanged: {
                app.activeProvider = currentIndex
            }
        }

        Label {
            text: qsTr("Model:")
            visible: providerCombo.currentIndex === 0 || providerCombo.currentIndex === 2
        }
        ComboBox {
            id: modelCombo
            Layout.fillWidth: true
            visible: providerCombo.currentIndex === 0 || providerCombo.currentIndex === 2
            model: providerCombo.currentIndex === 0 ? root.qwenModels : root.cosyvoiceModels
        }

        Label { text: qsTr("Language:") }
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
        ComboBox {
            id: cosyvoiceLangCombo
            Layout.fillWidth: true
            visible: providerCombo.currentIndex === 2
            model: root.cosyvoiceLangNames
        }

        Label {
            text: qsTr("Region:")
            visible: providerCombo.currentIndex === 0 || providerCombo.currentIndex === 2
        }
        ComboBox {
            id: regionCombo
            Layout.fillWidth: true
            visible: providerCombo.currentIndex === 0 || providerCombo.currentIndex === 2
            model: [
                { text: qsTr("Beijing (China Mainland)"), value: 0 },
                { text: qsTr("Singapore (International)"), value: 1 }
            ]
            textRole: "text"
            currentIndex: config.region
            onActivated: {
                config.region = currentIndex
            }
        }
    }
}
