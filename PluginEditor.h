#pragma once

#include "PluginProcessor.h"
#include <juce_gui_basics/juce_gui_basics.h>
#include "Layout.h"
#include "NineHandsMenu.h"
#include "NineHandsWindow.h"

//==============================================================================
// Potard RATE / DEPTH : le corps (et ses reflets) fait partie du fond, seul le repere peint tourne.
//==============================================================================
class PedalKnob : public juce::Component
{
public:
    explicit PedalKnob (juce::RangedAudioParameter& p);
    void paint (juce::Graphics&) override {}
    bool hitTest (int x, int y) override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override;
    void mouseDoubleClick (const juce::MouseEvent&) override;
    void mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails&) override;
    float getValue() const { return value; }
    bool isDragging() const { return dragging; }
    std::function<void()> onRightClick, onUserChange;

private:
    void setV (float v);
    juce::ParameterAttachment attachment;
    float value = 5.0f, startV = 5.0f;
    bool dragging = false;
};

//==============================================================================
// Selecteur MODE a 8 positions (crans de 42,9 degres), rotation animee ; clic sur une etiquette = cette position
//==============================================================================
class ModeKnob : public juce::Component
{
public:
    explicit ModeKnob (juce::RangedAudioParameter& p);
    void paint (juce::Graphics&) override {}
    bool hitTest (int x, int y) override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override;
    void mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails&) override;
    bool tick();
    void moveTo (int p);
    float getShownAngle() const { return shownAngle; }
    int getPosition() const { return pos; }
    std::function<void()> onRightClick, onUserChange;

private:
    juce::ParameterAttachment attachment;
    int pos = 0, dragStartPos = 0;
    float shownAngle = 0.0f, targetAngle = 0.0f;
    // crans (comme Ring Think) : deplacement accumule, saut instantane d'un cran entier tous les 16 px
    float accum = 0.0f;
    juce::Point<float> lastDrag;
    bool dragging = false;
};

//==============================================================================
// Footswitch (reference Echoflex) : bascule des l'appui, bouton assombri tant qu'on appuie.
// Appui maintenu (> 0,45 s) quand l'effet etait coupe = momentane.
//==============================================================================
class FootSwitchArea : public juce::Component
{
public:
    FootSwitchArea (juce::RangedAudioParameter& active, std::atomic<float>* flexi);
    void paint (juce::Graphics&) override {}
    void mouseDown (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override;
    bool hitTest (int x, int y) override;
    bool isPressed() const { return pressed; }
    std::function<void()> onRightClick, onUserChange, onPressChange;

private:
    bool value = false, pressed = false, turnedOnByPress = false;
    double downTime = 0.0;
    std::atomic<float>* flexi = nullptr;
    juce::ParameterAttachment attachment;
};

//==============================================================================
// menus clic droit au design d'Octopus (NineHandsMenu.h) + poignee de redimensionnement discrete
struct PipelineLookAndFeel : public NineHandsMenu::MenuLnf
{
    void drawCornerResizer (juce::Graphics& g, int w, int h, bool over, bool dragging) override
    {
        const float a = dragging ? 0.55f : (over ? 0.38f : 0.16f);
        g.setColour (juce::Colours::white.withAlpha (a));
        const float s = (float) juce::jmin (w, h);
        for (float k : { 0.30f, 0.58f, 0.86f })
            g.drawLine (s * (1.0f - k), s - 1.0f, s - 1.0f, s * (1.0f - k), 1.0f);
    }
};

//==============================================================================
class PipelineAudioProcessorEditor : public juce::AudioProcessorEditor,
                                     private juce::Timer
{
public:
    explicit PipelineAudioProcessorEditor (PipelineAudioProcessor&);
    ~PipelineAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;
    void parentHierarchyChanged() override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseMove (const juce::MouseEvent&) override;
    void mouseExit (const juce::MouseEvent&) override;

    // repere du fond (pedale plein cadre, image 1235 x 1800 px / 2). Hauteurs de fenetre des pedales simples :
    // taille par defaut = taille minimale 493 px (« 60 % »), 100 % = 958 px, jusqu'a 150 %.
    static constexpr float baseW = layout::frameW;
    static constexpr float baseH = layout::frameH;
    static constexpr int defaultH = 493;
    static constexpr int refH = 958;
    static constexpr int maxH = refH * 3 / 2;
    static constexpr int numSizes = 3;          // 60 % (defaut d'origine) / 75 % / 100 %
    static int sizeHeight (int idx);

    void setScaledHeight (int h);
    void forceRenderScale (float sc) { forcedScale = sc; rebuildCaches (sc); }   // captures (outil de rendu)
    void showStatus();

private:
    void timerCallback() override;
    void useSoftwareRenderer();
    void visibilityChanged() override;
    void askRepaint (juce::Rectangle<int> r);
public:
    juce::PopupMenu buildContextMenu (int learnIdx = -1);   // menu clic droit (aussi pour l'outil de controle des menus)
    void setGlowPercent (int pc);                            // clic droit > Glow intensity
private:
    int glowPc = 100;                      // clic droit > Glow intensity : lumiere de la LED sur la facade (25 a 100 %)
    double lastGlowReadMs = 0.0;
    float glowAmt() const { return (float) glowPc / 100.0f; }
    void showContextMenu (int learnIdx = -1);
    void handleMidiMenu (int r);
    void showPresetMenu();
    void stepPreset (int delta);
    void say (const juce::String&);                         // message bref a la place du nom du preset
    void rebuildCaches (float scale = 0.0f);
    float physicalScale() const;
    juce::Rectangle<int> scaled (juce::Rectangle<float> r) const;
    juce::String rateText (float v) const;
    juce::String buildStatusLine() const;
    juce::String buildInfoLine() const;
    juce::String buildPresetLine() const;
    int modeLabelAt (juce::Point<float> unitPos) const;
    void drawLed (juce::Graphics&);
    void drawKnobs (juce::Graphics&);
    // potards en calques (ombre, couronne, chapeau, repere : tournent ensemble ; reflets : fixes), lumiere en haut a gauche a 45 deg
    // caches a la taille physique (reconstruits par le timer) : [0] RATE / DEPTH, [1] MODE (sans point)
    // couronne moletee : 16 images sur une periode du moletage (4 deg), eclairees chacune avec la lumiere fixe -> le moletage
    // tourne mais ses reflets restent du cote de la lumiere ; l'image est choisie selon l'angle, jamais tournee
    static constexpr int crownFrames = 16, crownTeeth = 90;
    juce::Image kShadow, kCrownStrip, kCap, kMarker, kMarkerNoDot, kHighlight;
    struct KnobCache { juce::Image stack, shadow, highlight; juce::Image crown[crownFrames]; };
    KnobCache kCache[2];
    void buildKnobCaches (float pxPerUnit);
    void drawFootswitch (juce::Graphics&);
    void drawDisplay (juce::Graphics&);
    juce::Font presetFont (float availW);
    float presetFontAvail = -1.0f, presetFontH = 22.0f;

    PipelineAudioProcessor& proc;
    PipelineLookAndFeel lnf;
    NineHandsWindow::HostLock hostLock;    // fenetre du DAW : jamais sous 60 %, jamais au-dela de 150 %
    NineHandsWindow::SizeKeeper sizeKeeper;
    NineHandsPresets::Menus userPresets { proc.presets, *this, [this] (const juce::String& s) { say (s); } };

    juce::Image background, controls, bgScaled, glowLed, glowLedS, ledOn;
    // serigraphie vectorielle (textes, graduations, filets, cadre), logo et vagues : cuits dans le cache a la resolution physique
    std::unique_ptr<juce::Drawable> logo, waves;
    juce::Path printPath, framePath, labelPath[8];
    juce::Rectangle<float> labelBox[8];
    void buildPrint();
    void drawVectorLayer (juce::Graphics&);
    float forcedScale = 0.0f;
    // etiquettes du selecteur allumees en bleu (ecriture LED), fondu a l'allumage / extinction
    float labelLit[8] {}, drawnLabel[8] { -1, -1, -1, -1, -1, -1, -1, -1 };
    void drawModeLabels (juce::Graphics&);
    int cacheW = 0, cacheH = 0;
    float cacheScale = 0.0f;
    int resizeSettle = 0;
    void* lastPeer = nullptr;
    double lastPaintMs = 0.0, repaintAskedMs = 0.0, lastScaleCheckMs = 0.0, lastRendererCheckMs = 0.0;
    juce::Typeface::Ptr labelFace, boldFace, pMedium, pBold, pLight;

    PedalKnob rateKnob, depthKnob;
    ModeKnob modeKnob;
    FootSwitchArea foot;

    // animation
    float ledLevel = 0.0f, drawnLed = -1.0f;
    float drawnKnob[2] { -1.0f, -1.0f };
    int lastChanged = -1;
    float statusAlpha = 0.0f, drawnStatus = -1.0f;
    double statusUntil = 0.0;
    juce::String lastLine1, lastInfo, lastPreset;
    float lastValues[8];
    int lastPresetCounter = 0, lastMidiCount = 0, midiFlash = 0;
    int hoverZone = 0, drawnHover = -1;
    float peakCents = 0.0f;              // ecart de hauteur crete (affichage, retombe doucement)
    // oscilloscope de l'ecran : forme de la modulation de hauteur (mode, vitesse, profondeur), defile en temps reel
    static constexpr int histN = 64;     // 64 images a 30 Hz = ~2,1 s
    float envHist[histN] {}, centsHist[histN] {};
    int histPos = 0;
    double scopePhase = 0.0, lastScopeMs = 0.0;
    bool scopeWasLive = true;
    void drawScope (juce::Graphics&, juce::Rectangle<float>);
    double infoNextMs = 0.0;

    juce::String learnLine;
    double learnLineUntil = 0.0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PipelineAudioProcessorEditor)
};
