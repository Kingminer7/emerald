#pragma once

#include <Geode/ui/Popup.hpp>

namespace emerald::nodes {
    /// A popup that has pages. Who would have thought?
    /// Pages created in init have ids by default.
    class PagedPopup : public geode::Popup {
    protected:
        /// Same as geode::Popup::init but with the pages parameter.
        /// Pages created here have ids by default.
        /// @param pages How many pages to add.
        bool init(unsigned int pages, float width, float height, geode::ZStringView bg = "GJ_square01.png", const cocos2d::CCRect& bgRect = {});
        /// Same as geode::Popup::init but with the pages parameter.
        /// Pages created here have ids by default.
        /// @param pages How many pages to add.
        bool init(unsigned int pages, const cocos2d::CCSize& size, geode::ZStringView bg = "GJ_square01.png", const cocos2d::CCRect& bgRect = {});

        /// Updates the visibility of the left and right arrow buttons
        void updateButtons();
    public:
        /// Gets all of the pages of the popup.
        const std::vector<CCLayer*>& getPages();
        /// Gets a specific page of the popup.
        CCLayer* getPage(int page);
        /// Gets the index of a page from the popup.
        int getIndex(CCLayer* page);
        /// Adds a page at the given index. Negative index is distance from the back.
        /// Does not add or change ids, unlike in init.
        void addPage(CCLayer* page, int index = -1);
        /// Removes a page from the popup.
        void removePage(CCLayer* page);
        /// Removes a page from the popup.
        void removePage(int page);

        /// Gets the page currently visible.
        CCLayer* getCurrentPage();
        /// Gets the index of the page currently visible.
        int getCurrentIndex();
        /// Changes to the page provided.
        void setCurrentPage(CCLayer* page);
        /// Changes to the page at the index provided.
        void setCurrentPage(int index);

        /// If true, then the arrows will be visible on the first and last pages, and pressing will send you to the other end.
        void setLooped(bool loop);
        /// Returns if the pages are looped.
        bool isLooped();

        /// Sets the scale and offset of the arrows. By default, arrows are at 1x scale and offset 8 units to the right.
	    void setArrowStuff(float scale, const cocos2d::CCPoint& offset);

        #ifdef EMERALD_DEVTOOLS
        /// Called automatically if EMERALD_DEVTOOLS is defined.
        /// You don't need to call this.
        static void registerDevTools();
        #endif
    protected:
        CCLayer* m_pageContainer = nullptr;
        std::vector<CCLayer*> m_pages{};
        CCLayer* m_currentPage = nullptr;
        int m_currentIdx = 0;
        bool m_looped = true;

        geode::Button* m_leftBtn = nullptr;
        geode::Button* m_rightBtn = nullptr;
    };
}
