#pragma once
#ifndef ADD_LOADINGDTO_H
#define ADD_LOADINGDTO_H

#include OATPP_CODEGEN_BEGIN(DTO)

class ADD_LoadingDTO : public oatpp::DTO {
    DTO_INIT(ADD_LoadingDTO, DTO);

  
    DTO_FIELD(Int64, waybill_id);
    DTO_FIELD_INFO(waybill_id) {
        info->description = "运单号";
        info->required = true;
    }

   
    DTO_FIELD(Int32, type);
    DTO_FIELD_INFO(type) {
        info->description = "装卸类型：1=装货，2=卸货";
        info->required = true;
    }


    DTO_FIELD(Float64, load_pound_list_quantity);
    DTO_FIELD_INFO(load_pound_list_quantity) {
        info->description = "装货磅重";
    }


    DTO_FIELD(Float64, unload_pound_list_quantity);
    DTO_FIELD_INFO(unload_pound_list_quantity) {
        info->description = "卸货磅重";
    }

   
    DTO_FIELD(String, location);
    DTO_FIELD_INFO(location) {
        info->description = "装卸位置";
    }

    DTO_FIELD(Float64, latitude);
    DTO_FIELD_INFO(latitude) {
        info->description = "纬度";
    }

  
    DTO_FIELD(Float64, longitude);
    DTO_FIELD_INFO(longitude) {
        info->description = "经度";
    }


    DTO_FIELD(String, scene_attachment);
    DTO_FIELD_INFO(scene_attachment) {
        info->description = "人车合影";
    }


    DTO_FIELD(String, pound_list_attachment);
    DTO_FIELD_INFO(pound_list_attachment) {
        info->description = "磅单";
    }


    DTO_FIELD(String, attachment);
    DTO_FIELD_INFO(attachment) {
        info->description = "凭证";
    }


    DTO_FIELD(String, load_time);
    DTO_FIELD_INFO(load_time) {
        info->description = "装货上传时间";
    }


    DTO_FIELD(String, unload_time);
    DTO_FIELD_INFO(unload_time) {
        info->description = "卸货上传时间";
    }


    std::string validate() {
    
        if (!waybill_id)
        {
            return "运单号不能为空";
        }

        if (!type)
        {
            return "装卸类型不能为空";
        }
        if (type != 1 && type != 2)
        {
            return "装卸类型只能是1(装货)或者2(卸货)";
        }

 
        if (type == 1)
        {

            if (!load_pound_list_quantity || *load_pound_list_quantity < 0.01 || *load_pound_list_quantity > 999999.0)
            {
                return "装货磅重范围必须在0.01 ~ 999999之间";
            }
            if (!load_time || load_time->empty())
            {
                return "装货类型时，load_time不能为空";
            }
        }
        else if (type == 2)
        {
            if (!unload_pound_list_quantity || *unload_pound_list_quantity < 0.01 || *unload_pound_list_quantity > 999999.0)
            {
                return "卸货磅重范围必须在0.01 ~ 999999之间";
            }
            if (!unload_time || unload_time->empty())
            {
                return "卸货类型时，unload_time不能为空";
            }
        }


        if (latitude && (*latitude < -90.0 || *latitude > 90.0))
        {
            return "纬度范围必须在 -90 ~ 90 之间";
        }

        if (longitude && (*longitude < -180.0 || *longitude > 180.0))
        {
            return "经度范围必须在 -180 ~ 180 之间";
        }

        return "";
    }
};

#include OATPP_CODEGEN_END(DTO)
#endif
