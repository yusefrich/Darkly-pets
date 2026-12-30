// SPDX-License-Identifier: GPL-2.0-or-later
#include "darklydecoration.h"
#include <KDecoration3/DecorationShadow>
#include <QImageReader>
#include <QPainter>
#include <QStandardPaths>
#include <QVariantAnimation>
#include <kwin/input.h>
#include <kwin/input_event.h>
#include <kwin/window.h>
#include <kwin/workspace.h>
#include "petgeometry.h"
#include <utility>

namespace Darkly
{
// A shadow has no input surface. Share one filter among all decorated windows.
class PetInput final : public KWin::InputEventFilter
{
public:
    PetInput() : InputEventFilter(KWin::InputFilterOrder::Popup)
    {
        KWin::input()->installInputEventFilter(this);
    }
    QHash<KDecoration3::Decoration *, Decoration *> decorations;
    bool pointerButton(KWin::PointerButtonEvent *event) override
    {
        if (event->button != Qt::LeftButton)
            return false;
        if (event->state == KWin::PointerButtonState::Released)
            return std::exchange(pressed, false);
        if (!KWin::workspace() || event->modifiers || (event->buttons & ~Qt::LeftButton))
            return false;
        const auto &stack = KWin::workspace()->stackingOrder();
        for (auto it = stack.crbegin(); it != stack.crend(); ++it) {
            auto *w = *it;
            if (w->isDeleted() || !w->isShown() || !w->isOnCurrentDesktop() || !w->isOnCurrentActivity())
                continue;
            auto *d = decorations.value(w->decoration());
            if (d && d->petOutside() && d->clickPet(event->position - w->frameGeometry().topRight())) {
                pressed = true;
                return true;
            }
            if (w->hitTest(event->position))
                break;
        }
        return false;
    }
private:
    bool pressed = false;
};

const QImage &Decoration::petImage()
{
    // Decode once per plugin load. Local overrides are artwork only.
    static const QImage pet = [] {
        const QString path = QStandardPaths::locate(QStandardPaths::GenericDataLocation,
                                                    QStringLiteral("darkly-pets/pet.png"));
        if (!path.isEmpty()) {
            QImageReader reader(path, "png");
            reader.setAutoDetectImageFormat(false);
            const QSize dimensions = reader.size();
            if (!dimensions.isEmpty() && dimensions.width() <= 2048 && dimensions.height() <= 2048) {
                const QImage image = reader.read();
                if (!image.isNull())
                    return image;
            }
        }
        return QImage(QStringLiteral(":/darklypets/pet.svg"));
    }();
    return pet;
}

void Decoration::initPet()
{
    static std::weak_ptr<PetInput> filter;
    if (KWin::input() && KWin::workspace()) {
        m_petInput = filter.lock();
        if (!m_petInput)
            filter = m_petInput = std::make_shared<PetInput>();
        m_petInput->decorations.insert(this, this);
        connect(this, &QObject::destroyed, [key = static_cast<KDecoration3::Decoration *>(this), weak = filter] {
            if (auto input = weak.lock())
                input->decorations.remove(key);
        });
    }
    m_hop = new QVariantAnimation(this);
    m_hop->setDuration(380);
    m_hop->setStartValue(0.0);
    m_hop->setEndValue(1.0);
    connect(m_hop, &QVariantAnimation::valueChanged, this, [this] {
        if (petOutside())
            createShadow();
        else
            update();
    });
}

bool Decoration::petOutside() const
{
    return m_petInput && !m_preview && !window()->isMaximized() && !window()->isMaximizedVertically()
        && !window()->adjacentScreenEdges().testFlag(Qt::TopEdge);
}

bool Decoration::clickPet(const QPointF &point)
{
    if (!m_hop || !m_internalSettings || hideTitleBar() || !m_petRect.contains(point))
        return false;
    if (!Pet::hit(petImage(), m_petRect, point))
        return false;
    m_hop->stop();
    m_hop->start();
    return true;
}

QRectF Decoration::petFrame(QRectF target) const
{
    if (!m_hop || m_hop->state() != QAbstractAnimation::Running)
        return target;
    return Pet::frame(target, m_hop->currentValue().toReal(), petOutside());
}

// Extend the fixed top-right slice of the nine-patch. Keep the original
// stretch column and repeat it to the right so no part of the pet stretches.
void Decoration::applyPetShadow(const std::shared_ptr<KDecoration3::DecorationShadow> &base)
{
    m_petRect = {};
    if (!petOutside() || hideTitleBar() || captionHeight() <= 0 || petImage().isNull()) {
        setShadow(base);
        return;
    }
    // Outside hit coordinates are relative to the top right, even during resize.
    setShadow(Pet::compose(base, petImage(), captionHeight(), m_hop->currentValue().toReal(), m_petRect));
}
} // namespace Darkly
