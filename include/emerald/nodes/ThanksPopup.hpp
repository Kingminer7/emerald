#pragma once

#include "PagedPopup.hpp"
#include "Styling.hpp"

namespace emerald::nodes {
    class ThanksPopup : public PagedPopup {
    protected:
        bool init(style::Style style);
    public:
        static ThanksPopup* create(style::Style style);
    };
}