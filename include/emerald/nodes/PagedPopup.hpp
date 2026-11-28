#pragma once

#include <Geode/ui/Popup.hpp>

namespace emerald::nodes {
    class PagedPopup : public geode::Popup {
    protected:
        bool init(unsigned int pages, float width, float height, geode::ZStringView bg = "GJ_square01.png", cocos2d::CCRect bgRect = {});
        bool init(unsigned int pages, cocos2d::CCSize size, geode::ZStringView bg = "GJ_square01.png", cocos2d::CCRect bgRect = {});

        void updateButtons();
    public:
        const std::vector<CCLayer*>& getPages();
        CCLayer* getPage(int page);
        int getIndex(CCLayer* page);
        /// Does not add or adjust ids.
        void addPage(CCLayer* page, int index = -1);
        void removePage(CCLayer* page);
        void removePage(int page);

        CCLayer* getCurrentPage();
        int getCurrentIndex();
        void setCurrentPage(CCLayer* page);
        void setCurrentPage(int index);

        void setLooped(bool loop);
        bool isLooped();

	void setArrowStuff(float scale, const cocos2d::CCPoint& offset);

        #ifdef EMERALD_DEVTOOLS
        /// Called automatically if EMERALD_DEVTOOLS is defined.
        /// You don't need to call this.
        static void registerDevTools();
        #endif
    protected:
        std::vector<CCLayer*> m_pages{};
        CCLayer* m_currentPage = nullptr;
        int m_currentIdx = 0;
        bool m_looped = true;

        geode::Button* m_leftBtn = nullptr;
        geode::Button* m_rightBtn = nullptr;
    };
}
