package com.zeroone.star.tmsShipper.entity;

import com.baomidou.mybatisplus.annotation.*;
import lombok.AllArgsConstructor;
import lombok.Data;
import lombok.NoArgsConstructor;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * 联系人实体类
 * @author clrdja
 * @date 2026.11.29
 * @description 联系人实体类
 */
@Data
@AllArgsConstructor
@NoArgsConstructor
@TableName("t_shipper_contact")
public class ShipperContact implements Serializable {
    /**
     * 联系人ID
     */
    @TableId(type = IdType.AUTO)
    private Long contactId ;

    /**
     * 货主往来机构ID
     */
    private Long shipperId ;

    /**
     * 联系人姓名
     */
    private String contactName ;

    /**
     * 联系人电话
     */
    private String contactPhone ;

    /**
     * 职位
     */
    private String position ;

    /**
     * 备注
     */
    private String remark ;

    /**
     * 省份代码(原型未展示)
     */
    private Long provinceCode ;
    /**
     * 省份名称(原型未展示)
     */
    private String provinceName ;

    /**
     * 城市代码(原型未展示)
     */
    private Long cityCode ;
    /**
     * 城市名称(原型未展示)
     */
    private String cityName ;

    /**
     * 区域代码(原型未展示)
     */
    private Long districtCode ;
    /**
     * 区域名称(原型未展示)
     */
    private String districtName ;

    /**
     * 地址(原型未展示)
     */
    private String address ;

    /**
     * 默认标志: 0-否, 1-是
     */
    private Byte defaultFlag ;

    /**
     * 删除标志: 0-否, 1-是
     */
    @TableLogic(value = "0",delval = "1")
    private Byte deletedFlag ;

    /**
     * 创建时间
     */
    @TableField(fill = FieldFill.INSERT)
    private LocalDateTime createTime ;
    /**
     * 更新时间
     */
    @TableField(fill = FieldFill.INSERT_UPDATE)
    private LocalDateTime updateTime ;


}
