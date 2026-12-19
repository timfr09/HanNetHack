// $NHDT-Header: NetHack 5.0 qt_set.cpp 2024/02/29_04:15:56 NetHack-5.0:1.17 $
// Copyright (c) Warwick Allison, 1999.
// Qt4 conversion copyright (c) Ray Chason, 2012-2014.
// NetHack may be freely redistributed.  See license for details.

// qt_set.cpp -- Qt-specific settings, saved and restored by Qt so
//               persist not just across save/restore but into new games.

extern "C" {
#include "hack.h"
}

#include "qt_pre.h"
#include <QtGui/QtGui>
#if QT_VERSION >= 0x050000
# include <QtWidgets/QtWidgets>
#endif
#include "qt_post.h"
#ifdef Q_OS_UNIX
#include <sys/stat.h>
#endif
#include "qt_set.h"
#include "qt_set.moc"
#include "qt_glyph.h"
#include "qt_main.h"
#include "qt_bind.h"
#include "qt_xcmd.h"
#include "qt_str.h"

// Dialog box accessed via "Qt Settings..." in the games menu (non-OSX)
// or via "Preferences..." in the application menu (OSX):
//--
//      "Qt NetHack Settings"
//  "Map:"    [ ] Zoomed  -- check box
//            tilewidth   -- number entry spinner
//            tileheight  -- ditto
//  "Invent:" [ ] Shown   -- check box
//            dollwidth   -- number entry spinner
//            dollheight  -- ditto
//  "Font:"   fontsize    -- Huge:18pt, Large:14, Medium:12, Small:10, Tiny:8
//            [dismiss]   -- button
//--
// Map remembers 2 size pairs, one for Zoomed unchecked, another for checked.
// (Player controls whether the box is checked, using the dialog to manually
// switch back and forth if desired; nothing forces the Zoomed setting to
// specify larger tile size than not-Zoomed.)
// Paper doll inventory subset is shown or suppressed depending on check box.
// (It only remembers one tile size pair and that only matters when shown.
// The size could be different from both map settings but it is highly
// recommended that it match one of those unless Zoomed is never toggled.)
// The size preset supplies defaults for areas without a point size.
// Explicit NetHack font options take precedence over Qt preferences.

/* Used by tile/font-size patch below and in ../../src/files.c */
char *qt_tilewidth = NULL;
char *qt_tileheight = NULL;
char *qt_fontsize = NULL;
#if defined(QWS)
int qt_compact_mode = 1;
#else
int qt_compact_mode = 0;
#endif

namespace nethack_qt_ {

#define TILEWMIN 6
#define TILEHMIN 6

/* clang-format off */
NetHackQtSettings::NetHackQtSettings() :
    settings(),
    whichsize(_("&Zoomed"), this),
    tilewidth(this),
    tileheight(this),
    widthlbl(_("Tile &width:"), this),
    heightlbl(_("Tile &height:"), this),
#ifdef ENHANCED_PAPERDOLL
    dollshown(_("&Shown"), this),
    dollwidth(this),
    dollheight(this),
    dollwidthlbl(_("&Doll width:"), this),  // should "Doll tile width"...
    dollheightlbl(_("Doll height:"), this), // ...but that's too verbose
#endif
    fontsize(this),
    theglyphs(0)
/* clang-format on */
{
    int default_fontsize;
#ifdef Q_OS_UNIX
    // The game masks directory execute bits for its data files. Create
    // the user's Qt settings directory privately before QSettings writes.
    if (settings.scope() == QSettings::UserScope) {
        mode_t savedMask = umask(0077);
        QDir().mkpath(QFileInfo(settings.fileName()).absolutePath());
        umask(savedMask);
    }
#endif

    widthlbl.setBuddy(&tilewidth);
    tilewidth.setRange(TILEWMIN, 128);
    heightlbl.setBuddy(&tileheight);
    tileheight.setRange(TILEHMIN, 128);
    tilewidth.setValue(settings.value("tilewidth", 16).toInt());
    tileheight.setValue(settings.value("tileheight", 16).toInt());
#ifdef ENHANCED_PAPERDOLL
    dollwidthlbl.setBuddy(&dollwidth);
    dollwidth.setRange(TILEWMIN, 48);
    dollheightlbl.setBuddy(&dollheight);
    dollheight.setRange(TILEHMIN, 48);
    dollwidth.setValue(settings.value("dollwidth", 32).toInt());
    dollheight.setValue(settings.value("dollheight", 32).toInt());
    doll_is_shown = settings.value("dollShown", true).toBool();
    // needed the very first time
    settings.setValue("dollShown", QVariant(doll_is_shown));
#endif
    default_fontsize = settings.value("fontsize", 2).toInt();

    // these aren't currently part of the settings dialog; they're managed
    // by the extended commands menu ('#' command) and updateXcmd() below
    // but are included in qt_settings to be remembered across play sessions
    xcmd_by_row = settings.value("xcmdByRow", false).toBool();
    xcmd_set = settings.value("xcmdSet", all_cmds).toInt();

    // Tile/font sizes read from .nethackrc
    if (qt_tilewidth != NULL) {
        tilewidth.setValue(atoi(qt_tilewidth));
        free(qt_tilewidth);
        qt_tilewidth = NULL;
    }
    if (qt_tileheight != NULL) {
        tileheight.setValue(atoi(qt_tileheight));
        free(qt_tileheight);
        qt_tileheight = NULL;
    }
    initialSize = 2;
    if (qt_fontsize != NULL) {
        switch (tolower(qt_fontsize[0])) {
        case 'h':
            default_fontsize = 0;
            break;
        case 'l':
            default_fontsize = 1;
            break;
        case 'm':
            default_fontsize = 2;
            break;
        case 's':
            default_fontsize = 3;
            break;
        case 't':
            default_fontsize = 4;
            break;
        }
        initialSize = qBound(0, default_fontsize, 4);
        free(qt_fontsize);
        qt_fontsize = NULL;
    }

    theglyphs = new NetHackQtGlyphs();
    if (!theglyphs->no_tiles) {
        resizeTiles();

        connect(&whichsize, SIGNAL(toggled(bool)), this,
                SLOT(setGlyphSize(bool)));
        connect(&tilewidth, SIGNAL(valueChanged(int)), this,
                SLOT(resizeTiles()));
        connect(&tileheight, SIGNAL(valueChanged(int)), this,
                SLOT(resizeTiles()));

#ifdef ENHANCED_PAPERDOLL
        connect(&dollshown, SIGNAL(toggled(bool)), this,
                SLOT(setDollShown(bool)));
        connect(&dollwidth, SIGNAL(valueChanged(int)), this,
                SLOT(resizeDoll()));
        connect(&dollheight, SIGNAL(valueChanged(int)), this,
                SLOT(resizeDoll()));
#endif
    } else {
        // paper doll requires map tiles and those just failed to load
        doll_is_shown = false;
    }

    fontsize.setObjectName("fontsize");
    fontsize.addItem(_("Huge"));
    fontsize.addItem(_("Large"));
    fontsize.addItem(_("Medium"));
    fontsize.addItem(_("Small"));
    fontsize.addItem(_("Tiny"));
    fontsize.setCurrentIndex(qBound(0, default_fontsize, 4));
    connect(&fontsize, SIGNAL(activated(int)), this, SLOT(changedFont()));

    int row = 0; // used like X11-style XtSetArg(), ++argc
    QGridLayout *grid = new QGridLayout(this);
    // dialog box label, spans first two rows and all three columns
    QLabel *settings_label = new QLabel(_("Qt NetHack Settings\n"), this);
    grid->addWidget(settings_label, row, 0, 2, 3), row += 2; // uses extra row
    settings_label->setAlignment(Qt::AlignHCenter | Qt::AlignTop);

    QLabel *map_label = new QLabel(_("&Map:"), this);
    map_label->setBuddy(&whichsize);
    grid->addWidget(map_label, row, 0), // "Map: [ ]Zoomed"
        grid->addWidget(&whichsize, row, 1), ++row;
    grid->addWidget(&widthlbl, row, 1), grid->addWidget(&tilewidth, row, 2),
        ++row;
    grid->addWidget(&heightlbl, row, 1), grid->addWidget(&tileheight, row, 2),
        ++row;

#ifdef ENHANCED_PAPERDOLL
    dollshown.QAbstractButton::setChecked(doll_is_shown);
    QLabel *doll_label = new QLabel(_("&Invent:"), this);
    doll_label->setBuddy(&dollshown);
    grid->addWidget(doll_label, row, 0), // "Invent: [ ]Shown"
        grid->addWidget(&dollshown, row, 1), ++row;
    grid->addWidget(&dollwidthlbl, row, 1),
        grid->addWidget(&dollwidth, row, 2), ++row;
    grid->addWidget(&dollheightlbl, row, 1),
        grid->addWidget(&dollheight, row, 2), ++row;
#endif

    QLabel *flabel = new QLabel(_("&Base size:"), this);
    flabel->setBuddy(&fontsize);
    grid->addWidget(flabel, row, 0), grid->addWidget(&fontsize, row, 1),
        ++row;

    setupFonts(grid, row);

    QPushButton *dismiss = new QPushButton(_("Dismiss"), this);
    dismiss->setDefault(true);
    grid->addWidget(dismiss, row, 0, 1, 3), ++row;
    grid->setRowStretch(row - 1, 0);
    grid->setColumnStretch(1, 1);
    grid->setColumnStretch(2, 2);
    grid->activate();

    connect(dismiss, SIGNAL(clicked()), this, SLOT(accept()));
    adjustSize();
}

NetHackQtGlyphs&
NetHackQtSettings::glyphs()
{
    // Caveat:
    //  'theglyphs' will be Null if the tiles file couldn't be loaded;
    //  the game can still proceed with an ascii map in that situation.
    return *theglyphs;
}

// Use the same names as NetHack's window options. Configured values
// are read-only here and never copied into another profile's QSettings.
void
NetHackQtSettings::setupFonts(QGridLayout *grid, int& row)
{
    const char *areas[] = { "message", "status", "menu", "text" };
    const char *labels[] = { _("Messages"), _("Status"), _("Menus"), _("Text windows") };
    const char *configured[] = { iflags.wc_font_message, iflags.wc_font_status,
                                 iflags.wc_font_menu, iflags.wc_font_text };
    const int sizes[] = { iflags.wc_fontsiz_message, iflags.wc_fontsiz_status,
                          iflags.wc_fontsiz_menu, iflags.wc_fontsiz_text };
#if QT_VERSION >= 0x060000
    QStringList available = QFontDatabase::families();
    QStringList korean = QFontDatabase::families(QFontDatabase::Korean);
#else
    QFontDatabase db;
    QStringList available = db.families();
    QStringList korean = db.families(QFontDatabase::Korean);
#endif
    if (is_korean_locale() && !korean.isEmpty()) {
        autoFamily = korean.first();
        for (const char *name : { "Malgun Gothic", "Apple SD Gothic Neo",
                                  "Noto Sans CJK KR", "Noto Sans KR", "NanumGothic" }) {
            if (korean.contains(name)) {
                autoFamily = name;
                break;
            }
        }
        if (korean.contains("Noto Sans Mono CJK KR"))
            autoFixed = "Noto Sans Mono CJK KR";
    }

    grid->addWidget(new QLabel(_("Font family"), this), row, 1);
    grid->addWidget(new QLabel(_("Size (pt)"), this), row++, 2);
    for (int i = 0; i < AreaCount; ++i) {
        QComboBox *family = families[i] = new QComboBox(this);
        QSpinBox *size = points[i] = new QSpinBox(this);
        family->setObjectName(QString("font_") + areas[i]);
        size->setObjectName(QString("font_size_") + areas[i]);
        family->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
        family->setMinimumContentsLength(19);
        family->addItem(_("Automatic"));
        family->addItems(available);
        bool specified = configured[i] && *configured[i];
        QString name = specified ? QString::fromUtf8(configured[i])
                                 : settings.value(family->objectName()).toString();
        int index = available.indexOf(name);
        if (specified && index < 0) {
            index = family->count() - 1;
            family->addItem(name);
        }
        family->setCurrentIndex(index + 1);
        size->setRange(5, 50); // 5 is the sentinel for the shared preset
        size->setSpecialValueText(_("Preset"));
        size->setValue(sizes[i] > 0 ? qBound(6, sizes[i], 50)
                                    : settings.value(size->objectName(), 5).toInt());
        family->setEnabled(!specified);
        size->setEnabled(sizes[i] <= 0);
        if (specified)
            family->setToolTip(_("Set in the NetHack configuration file"));
        if (sizes[i] > 0)
            size->setToolTip(_("Set in the NetHack configuration file"));
        QLabel *label = new QLabel(labels[i], this);
        label->setBuddy(family);
        grid->addWidget(label, row, 0);
        grid->addWidget(family, row, 1);
        grid->addWidget(size, row++, 2);
        connect(family, SIGNAL(currentIndexChanged(int)), this, SLOT(changedFont()));
        connect(size, SIGNAL(valueChanged(int)), this, SLOT(changedFont()));
    }
    preview = new QLabel(this);
    preview->setObjectName("fontPreview");
    preview->setAlignment(Qt::AlignCenter);
    preview->setWordWrap(true);
    preview->setFrameStyle(QFrame::StyledPanel);
    preview->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
    grid->addWidget(preview, row++, 0, 1, 3);
    previewFont(Message);
    QPushButton *reset = new QPushButton(_("Reset fonts"), this);
    reset->setObjectName("resetFonts");
    grid->addWidget(reset, row++, 0, 1, 3);
    connect(reset, SIGNAL(clicked()), this, SLOT(resetFonts()));
}

void
NetHackQtSettings::previewFont(FontArea area)
{
    QFont f = areaFont(area, area == Text);
    preview->setFont(f);
    preview->setText(_("Dungeon 1   HP 16/16"));
    preview->setToolTip(QFontInfo(f).family());
}

void
NetHackQtSettings::changedFont()
{
    FontArea area = Message;
    if (sender() == &fontsize)
        settings.setValue("fontsize", fontsize.currentIndex());
    for (int i = 0; i < AreaCount; ++i) {
        if (sender() == families[i]) {
            area = static_cast<FontArea>(i);
            settings.setValue(families[i]->objectName(),
                              families[i]->currentIndex() ? families[i]->currentText() : QString());
        } else if (sender() == points[i]) {
            area = static_cast<FontArea>(i);
            settings.setValue(points[i]->objectName(), points[i]->value());
        }
    }
    previewFont(area);
    emit fontChanged();
}

void
NetHackQtSettings::resetFonts()
{
    settings.remove("fontsize");
    fontsize.setCurrentIndex(initialSize);
    for (int i = 0; i < AreaCount; ++i) {
        families[i]->blockSignals(true);
        points[i]->blockSignals(true);
        if (families[i]->isEnabled())
            families[i]->setCurrentIndex(0);
        if (points[i]->isEnabled())
            points[i]->setValue(points[i]->minimum());
        settings.remove(families[i]->objectName());
        settings.remove(points[i]->objectName());
        families[i]->blockSignals(false);
        points[i]->blockSignals(false);
    }
    previewFont(Message);
    emit fontChanged();
}


void
NetHackQtSettings::resizeTiles()
{
    tileWidth = tilewidth.value();
    tileHeight = tileheight.value();

    settings.setValue("tilewidth", tileWidth);
    settings.setValue("tileheight", tileHeight);

    if (theglyphs) {
        theglyphs->setSize(tileWidth, tileHeight);
        emit tilesChanged();
    }
}

void
NetHackQtSettings::toggleGlyphSize()
{
    whichsize.toggle();
}

void
NetHackQtSettings::setGlyphSize(bool which UNUSED)
{
    QSize n = QSize(tilewidth.value(), tileheight.value());
    if (othersize.isValid()) {
        tilewidth.blockSignals(true);
        tileheight.blockSignals(true);
        tilewidth.setValue(othersize.width());
        tileheight.setValue(othersize.height());
        tileheight.blockSignals(false);
        tilewidth.blockSignals(false);
        resizeTiles();
    }
    othersize = n;
}

#ifdef ENHANCED_PAPERDOLL
void
NetHackQtSettings::resizeDoll()
{
    dollWidth = dollwidth.value();
    dollHeight = dollheight.value();

    settings.setValue("dollwidth", dollWidth);
    settings.setValue("dollheight", dollHeight);
    settings.setValue("dollShown", doll_is_shown);

    //NetHackQtMainWindow::resizePaperDoll(doll_is_shown);
    NetHackQtMainWindow *w =
        static_cast<NetHackQtMainWindow *>(NetHackQtBind::mainWidget());
    w->resizePaperDoll(doll_is_shown);
}

void
NetHackQtSettings::toggleDollShown()
{
    dollshown.toggle();
}

void
NetHackQtSettings::setDollShown(bool on_off)
{
    if (on_off != doll_is_shown) {
        dollshown.QAbstractButton::setChecked(on_off);
        doll_is_shown = on_off;
        resizeDoll();
    }
}
#endif

// called from NetHackQtExtCmdRequestor::Retry()
void
NetHackQtSettings::updateXcmd(bool by_row, int which_set)
{
    // update 'settings' to have Qt store the revised values for next session
    xcmd_by_row = by_row;
    settings.setValue("xcmdByRow", QVariant(xcmd_by_row));
    xcmd_set = which_set;
    settings.setValue("xcmdSet", xcmd_set);
}

QFont
NetHackQtSettings::areaFont(FontArea area, bool fixed, bool heading) const
{
    static const int normal[] = { 18, 14, 12, 10, 8 };
    static const int mono[] = { 18, 14, 13, 10, 8 };
    static const int large[] = { 24, 18, 14, 12, 10 };
    int preset = fontsize.currentIndex();
    int pt = points[area]->value();
    if (pt == points[area]->minimum())
        pt = heading ? large[preset] : fixed ? mono[preset] : normal[preset];
    else if (heading)
        pt += 2;
    QString name = families[area]->currentIndex() > 0
                       ? families[area]->currentText() : fixed ? autoFixed : autoFamily;
    QFont f(name.isEmpty() ? (fixed ? "Monospace" : "times") : name, pt);
    if (fixed && name.isEmpty())
        f.setStyleHint(QFont::TypeWriter);
    return f;
}

bool
NetHackQtSettings::ynInMessages()
{
    return !qt_compact_mode && !iflags.wc_popup_dialog;
}

NetHackQtSettings *qt_settings;

} // namespace nethack_qt_
