#pragma once

#include "presentation.h"
#include "text_obj.h"
#include "../nlohmann/json.hpp"
#include <fstream>
#include <sstream>
#include <exception>

class presentation_io
{
public:
    static void save(presentation& pres, const std::string& filename)
    {
        if(filename.empty())
        {
            std::cout << "Error: Cannot save with empty filename.\n";
            return;
        }

        try
        {
            nlohmann::json j;
            j["current_slide_index"] = pres.get_current_index();
            j["slides"] = nlohmann::json::array();

            unsigned int slide_count = pres.get_slide_count();
            for(unsigned int i = 0; i < slide_count; i++)
            {
                slide* s = pres.get_slide(i);
                if(s == nullptr)
                    continue;

                nlohmann::json slide_json;
                slide_json["id"] = s->get_current();
                RGBA bg = s->get_background_color();
                slide_json["background_color"] = {{"r", bg.r}, {"g", bg.g}, {"b", bg.b}, {"a", bg.a}};
                slide_json["margin_top"] = s->get_margin_top();
                slide_json["margin_bottom"] = s->get_margin_bottom();
                slide_json["margin_left"] = s->get_margin_left();
                slide_json["margin_right"] = s->get_margin_right();

                slide_json["texts"] = nlohmann::json::array();
                unsigned int text_count = s->get_text_count();
                for(unsigned int text_idx = 0; text_idx < text_count; text_idx++)
                {
                    text_obj txt = s->get_text(text_idx);
                    nlohmann::json text_json;
                    text_json["value"] = txt.get_value();
                    text_json["font"] = txt.get_font();
                    text_json["mod"] = txt.get_mod();
                    text_json["allignment"] = txt.get_allignment();
                    RGBA txt_color = txt.get_text_color();
                    text_json["text_color"] = {{"r", txt_color.r}, {"g", txt_color.g}, {"b", txt_color.b}, {"a", txt_color.a}};
                    RGBA bg_color = txt.get_background_color();
                    text_json["background_color"] = {{"r", bg_color.r}, {"g", bg_color.g}, {"b", bg_color.b}, {"a", bg_color.a}};
                    text_json["length"] = txt.get_length();
                    text_json["weight"] = txt.get_weight();

                    unsigned int x = 0, y = 0;
                    unsigned int* pos = txt.get_position();
                    if(pos != nullptr)
                    {
                        x = pos[0];
                        y = pos[1];
                    }
                    text_json["position"] = nlohmann::json::array({x, y});
                    slide_json["texts"].push_back(text_json);
                }

                j["slides"].push_back(slide_json);
            }

            std::ofstream file(filename, std::ios::out | std::ios::trunc);
            if(!file.is_open())
            {
                std::cout << "Error: Cannot open file '" << filename << "' for writing.\n";
                return;
            }
            file << j.dump(4);
            file.close();
            std::cout << "Saved to " << filename << "\n";
        }
        catch(const std::exception& e)
        {
            std::cout << "Error saving presentation: " << e.what() << "\n";
        }
        catch(...)
        {
            std::cout << "Error: Unknown error occurred while saving.\n";
        }
    }

    static bool load(presentation& pres, const std::string& filename)
    {
        if(filename.empty())
        {
            return false;
        }

        std::ifstream file(filename);
        if(!file.is_open())
        {
            return false;
        }

        nlohmann::json j;
        file >> j;
        file.close();

        pres = presentation();

        if(j.contains("current_slide_index"))
        {
            pres.set_current_index(j["current_slide_index"]);
        }

        if(j.contains("slides") && j["slides"].is_array())
        {
            for(auto& slide_json : j["slides"])
            {
                std::unique_ptr<slide> s = std::make_unique<slide>();

                if(slide_json.contains("id"))
                {
                    s->position_set(std::to_string(slide_json["id"].get<unsigned int>()));
                }

                if(slide_json.contains("background_color"))
                {
                    auto bg = slide_json["background_color"];
                    std::string bg_str = std::to_string(bg["r"].get<unsigned int>()) + "," +
                                        std::to_string(bg["g"].get<unsigned int>()) + "," +
                                        std::to_string(bg["b"].get<unsigned int>()) + "," +
                                        std::to_string(bg["a"].get<unsigned int>());
                    s->change_background_color(bg_str);
                }

                if(slide_json.contains("margin_top"))
                {
                    s->change_margin_top(std::to_string(slide_json["margin_top"].get<unsigned int>()));
                }

                if(slide_json.contains("margin_bottom"))
                {
                    s->change_margin_bottom(std::to_string(slide_json["margin_bottom"].get<unsigned int>()));
                }

                if(slide_json.contains("margin_left"))
                {
                    s->change_margin_left(std::to_string(slide_json["margin_left"].get<unsigned int>()));
                }

                if(slide_json.contains("margin_right"))
                {
                    s->change_margin_right(std::to_string(slide_json["margin_right"].get<unsigned int>()));
                }

                if(slide_json.contains("texts") && slide_json["texts"].is_array())
                {
                    for(auto& text_json : slide_json["texts"])
                    {
                        text_obj txt;
                        if(text_json.contains("value"))
                            txt.change_value(text_json["value"].get<std::string>());
                        if(text_json.contains("font"))
                            txt.change_font(text_json["font"].get<std::string>());
                        if(text_json.contains("mod"))
                            txt.change_mod(text_json["mod"].get<std::string>());
                        if(text_json.contains("allignment"))
                            txt.change_allignment(text_json["allignment"].get<std::string>());
                        if(text_json.contains("text_color"))
                        {
                            auto tc = text_json["text_color"];
                            std::string tc_str = std::to_string(tc["r"].get<unsigned int>()) + "," +
                                                 std::to_string(tc["g"].get<unsigned int>()) + "," +
                                                 std::to_string(tc["b"].get<unsigned int>()) + "," +
                                                 std::to_string(tc["a"].get<unsigned int>());
                            txt.change_text_color(tc_str);
                        }
                        if(text_json.contains("background_color"))
                        {
                            auto bc = text_json["background_color"];
                            std::string bc_str = std::to_string(bc["r"].get<unsigned int>()) + "," +
                                               std::to_string(bc["g"].get<unsigned int>()) + "," +
                                               std::to_string(bc["b"].get<unsigned int>()) + "," +
                                               std::to_string(bc["a"].get<unsigned int>());
                            txt.change_background_color(bc_str);
                        }
                        if(text_json.contains("length"))
                            txt.change_length(std::to_string(text_json["length"].get<unsigned int>()));
                        if(text_json.contains("weight"))
                            txt.change_weight(std::to_string(text_json["weight"].get<unsigned int>()));
                        if(text_json.contains("position"))
                        {
                            auto pos = text_json["position"];
                            std::string pos_str = std::to_string(pos[0].get<unsigned int>()) + "," +
                                                  std::to_string(pos[1].get<unsigned int>());
                            txt.change_position(pos_str);
                        }
                        s->add_text(txt);
                    }
                }

                pres.add_slide(std::move(s), pres.get_slide_count());
            }
        }
        return true;
    }
};
