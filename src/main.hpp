#pragma once

class Helper {
public:
    static Helper* get();

    GJLevelList* m_list = nullptr;
    int m_page = 0;
};
