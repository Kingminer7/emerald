#include <emerald/ui/PagedPopup.hpp>
#include <emerald/Prelude.hpp>
#include <emerald/make/Make.hpp>
#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace emerald::prelude;

bool PagedPopup::init(unsigned int pages, float width, float height, geode::ZStringView bg, const cocos2d::CCRect& bgRect) {
    if (!Popup::init(width, height, bg, bgRect)) return false;
    if (pages == 0) {
        log::error("(Emerald) Cannot create a PagedPopup with 0 pages.");
        return false;
    }

    Make<CCLayer>::create()
        .store(m_pageContainer)
        .id("page-container")
        .size(width, height)
        .anchor(.5f, .5f)
        .parentAtPos(m_mainLayer, Anchor::Center);

    m_mainLayer->getLayout<CopySizeLayout>()->add(m_pageContainer);
    m_mainLayer->updateLayout();

    auto csl = CopySizeLayout::create();

    for (int i = 0; i < pages; i++) {
        auto page = Make<CCLayer>::create()
            .id(fmt::format("page-{}", i))
            .size(width, height)
            .anchor(.5f, .5f)
            .visible(false)
            .parentAtPos(m_pageContainer, Anchor::Center);
        m_pages.push_back(page);
        csl->add(page);
    }
    m_pageContainer->setLayout(csl);

    m_leftBtn = Make<Button>::createFrameName("GJ_arrow_01_001.png", [this](auto) {
        if (m_currentIdx == 0) {
            if (!m_looped) return;
            setCurrentPage(m_pages.size() - 1);
        } else {
            setCurrentPage(m_currentIdx - 1);
        }
    })
        .id("left-button")
        .parentAtPos(m_mainLayer, Anchor::Left);

    m_rightBtn = Make<Button>::createFrameName("GJ_arrow_01_001.png", [this](auto) {
        if (m_currentIdx == m_pages.size() - 1) {
            if (!m_looped) return;
            setCurrentPage(0);
        } else {
            setCurrentPage(m_currentIdx + 1);
        }
    })
        .id("right-button")
        .withDisplayNodeCast<CCSprite>([](auto node) {
            node.flipX(true);
        })
        .parentAtPos(m_mainLayer, Anchor::Right);

    setArrowStuff(1.f, CCPoint{8.f, 0.f});

    setCurrentPage(0);

    return true;
}
bool PagedPopup::init(unsigned int pages, const cocos2d::CCSize& size, geode::ZStringView bg, const cocos2d::CCRect& bgRect) {
    return init(pages, size.width, size.height, bg, bgRect);
}

void PagedPopup::updateButtons() {
    m_leftBtn->setVisible(m_pages.size() > 1 && (m_looped || m_currentIdx > 0));
    m_rightBtn->setVisible(m_pages.size() > 1 && (m_looped || m_currentIdx < m_pages.size() - 1));
}

const std::vector<CCLayer*>& PagedPopup::getPages() {
    return m_pages;
}

CCLayer* PagedPopup::getPage(int page) {
    if (m_pages.size() <= page) return nullptr;
    if (page < -1) page = m_pages.size() - page;
    if (page < -1) return nullptr;
    return m_pages[page];
}

int PagedPopup::getIndex(CCLayer* page) {
    auto it = std::ranges::find(m_pages, page);
    if (it != m_pages.begin()) {
        return std::distance(m_pages.begin(), it);
    }
    return -1;
}

void PagedPopup::addPage(CCLayer* page, int index) {
    if (m_pages.size() < index) {
        log::error("(Emerald) Cannot add page at index {} from PagedPopup when there's only {} pages.", index, m_pages.size());
        return;
    }
    if (index <= m_currentIdx) {
        m_currentIdx += 1;
    }
    m_pages.insert(m_pages.begin() + index, page);
    page->setVisible(false);
    m_pageContainer->addChild(page);
}

void PagedPopup::removePage(CCLayer* page) {
    auto found = std::ranges::find(m_pages, page);
    if (found == m_pages.end()) {
        log::error("(Emerald) Cannot remove page that isn't part of this PagedPopup.");
        return;
    }
    m_pages.erase(found);
    (*found)->removeFromParent();
    if (page == *found) {
        setCurrentPage(0);
    }
}

void PagedPopup::removePage(int page) {
    if (page >= m_pages.size()) {
        log::error("(Emerald) Cannot remove page at index {} from PagedPopup when there's only {} pages.", page, m_pages.size());
        return;
    }
    m_pages[page]->removeFromParent();
    m_pages.erase(m_pages.begin() + page);
    if (m_currentIdx == page) {
        setCurrentPage(0);
    }
}

CCLayer* PagedPopup::getCurrentPage() {
    return m_currentPage;
}

int PagedPopup::getCurrentIndex() {
    return m_currentIdx;
}

void PagedPopup::setCurrentPage(CCLayer* page) {
    auto found = std::ranges::find(m_pages, page);
    if (found == m_pages.end()) {
        log::error("(Emerald) Cannot change to page that isn't part of this PagedPopup.");
        return;
    }
    m_currentPage->setVisible(false);

    m_currentIdx = std::distance(m_pages.begin(), found);
    m_currentPage = page;
    m_currentPage->setVisible(true);
}

void PagedPopup::setCurrentPage(int index) {
    if (index >= m_pages.size()) {
        log::error("(Emerald) Cannot change to page at index {} from PagedPopup when there's only {} pages.", index, m_pages.size());
        return;
    }
    if (m_currentPage) m_currentPage->setVisible(false);
    m_currentIdx = index;
    m_currentPage = m_pages[index];
    m_currentPage->setVisible(true);

    updateButtons();
}

void PagedPopup::setLooped(bool looped) {
    m_looped = looped;
    updateButtons();
}

bool PagedPopup::isLooped() {
    return m_looped;
}

void PagedPopup::setArrowStuff(float scale, const CCPoint& offset) {
    m_leftBtn->setScale(scale);
    static_cast<AnchorLayoutOptions*>(m_leftBtn->getLayoutOptions())->setOffset({-m_leftBtn->getScaledContentWidth() / 2 - offset.x, offset.y});

    m_rightBtn->setScale(scale);
        static_cast<AnchorLayoutOptions*>(m_rightBtn->getLayoutOptions())->setOffset({m_rightBtn->getScaledContentWidth() / 2 + offset.x, offset.y});

    m_mainLayer->updateLayout();
}

#ifdef EMERALD_DEVTOOLS
#include <geode.devtools/API.hpp>

void PagedPopup::registerDevTools() {
    devtools::registerNode<PagedPopup>([](PagedPopup* node) {
        devtools::label("Paged Popup");
        devtools::label(fmt::format("Total Pages: {}", node->m_pages.size()));

        static PagedPopup* last = nullptr;

        if (devtools::property<bool>("Looped###paged-popup-looped", node->m_looped)) {
            node->updateButtons();
        }

        static int currentPage;
        static int lastCurrent;
        if (node != last || lastCurrent != node->m_currentIdx) {
            currentPage = node->m_currentIdx;
            lastCurrent = node->m_currentIdx;
        }
        if (devtools::property<int>("###paged-popup-current", currentPage)) {
            node->setCurrentPage(currentPage);
        }

        if (devtools::button("Previous Page###paged-popup-prev")) {
            node->m_leftBtn->activate();
        }
        devtools::sameLine();
        if (devtools::button("Next Page###paged-popup-next")) {
            node->m_rightBtn->activate();
        }

        static int pageToAdd;
        if (node != last) pageToAdd = node->m_pages.size();
        devtools::property<int>("###paged-popup-add", pageToAdd);
        devtools::sameLine();
        if (devtools::button("Add Page###paged-popup-add-btn")) {
            node->addPage(CCLayer::create(), pageToAdd);
            pageToAdd = node->m_pages.size();
        }

        static int pageToRemove;
        if (node != last) pageToRemove = 0;
        devtools::property<int>("###paged-popup-remove", pageToRemove);
        devtools::sameLine();
        if (devtools::button("Remove Page###paged-popup-remove-btn")) {
            node->removePage(pageToRemove);
            pageToRemove = 0;
        }

        last = node;
    });
}

$on_mod(Loaded) {
    devtools::waitForDevTools([] {
        PagedPopup::registerDevTools();
    });
}

#endif
