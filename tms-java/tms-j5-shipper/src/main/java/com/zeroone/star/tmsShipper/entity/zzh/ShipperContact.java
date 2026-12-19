package com.zeroone.star.tmsShipper.entity.zzh;

import com.baomidou.mybatisplus.annotation.FieldFill;
import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableLogic;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;

import java.io.Serializable;
import java.time.LocalDateTime;

@Data
@TableName("t_shipper_contact")
public class ShipperContact implements Serializable {

    private static final long serialVersionUID = 1L;

    @TableId(value = "contact_id", type = IdType.ASSIGN_ID)
    private Long contactId;

    private Long shipperId;
    private String contactName;
    private String contactPhone;
    private String position;
    private String remark;
    private Integer provinceCode;
    private String provinceName;
    private Integer cityCode;
    private String cityName;
    private Integer districtCode;
    private String districtName;
    private String address;
    private Integer defaultFlag;

    @TableLogic(value = "0", delval = "1")
    private Integer deletedFlag;

    @TableField(fill = FieldFill.INSERT)
    private LocalDateTime createTime;

    @TableField(fill = FieldFill.INSERT_UPDATE)
    private LocalDateTime updateTime;
}
