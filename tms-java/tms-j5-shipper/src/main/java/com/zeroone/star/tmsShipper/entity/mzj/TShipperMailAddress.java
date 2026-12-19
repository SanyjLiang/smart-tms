package com.zeroone.star.tmsShipper.entity.mzj;

import com.baomidou.mybatisplus.annotation.FieldFill;
import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableLogic;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;
import lombok.ToString;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：货主收件地址 t_shipper_mail_address
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author muzijiu
 * @version 1.0.0
 */
@Getter
@Setter
@ToString
@TableName("t_shipper_mail_address")
public class TShipperMailAddress implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 主键ID
     */
    @TableId("mail_address_id")
    private Long mailAddressId;

    /**
     * 货主id
     */
    private Long shipperId;

    /**
     * 收件人
     */
    private String receivePerson;

    /**
     * 收件人电话
     */
    private String receivePersonPhone;

    /**
     * 省份编码
     */
    private Integer receiveProvinceCode;

    /**
     * 省份名称
     */
    private String receiveProvinceName;

    /**
     * 城市编码
     */
    private Integer receiveCityCode;

    /**
     * 城市名称
     */
    private String receiveCityName;

    /**
     * 区县编码
     */
    private Integer receiveDistrictCode;

    /**
     * 区县名称
     */
    private String receiveDistrictName;

    /**
     * 详细地址
     */
    private String receiveAddress;

    /**
     * 删除标识：0否 1是
     */
    @TableLogic(value = "0", delval = "1")
    private Integer deletedFlag;

    /**
     * 默认标识：0否 1是
     */
    private Integer defaultFlag;

    /**
     * 创建时间
     */
    @TableField(fill = FieldFill.INSERT)
    private LocalDateTime createTime;

    /**
     * 更新时间
     */
    @TableField(fill = FieldFill.INSERT_UPDATE)
    private LocalDateTime updateTime;
}
