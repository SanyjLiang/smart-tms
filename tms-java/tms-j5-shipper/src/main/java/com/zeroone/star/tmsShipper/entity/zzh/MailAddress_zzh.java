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

/**
 * 货主收件地址（j5-zzh 自有副本，不依赖其他组员实体）。
 *
 * @author j5-zzh
 */
@Data
@TableName("t_shipper_mail_address")
public class MailAddress_zzh implements Serializable {

    private static final long serialVersionUID = 1L;

    @TableId(value = "mail_address_id", type = IdType.ASSIGN_ID)
    private Long mailAddressId;

    private Long shipperId;
    private String receivePerson;
    private String receivePersonPhone;
    private Integer receiveProvinceCode;
    private String receiveProvinceName;
    private Integer receiveCityCode;
    private String receiveCityName;
    private Integer receiveDistrictCode;
    private String receiveDistrictName;
    private String receiveAddress;
    private Integer defaultFlag;

    @TableLogic(value = "0", delval = "1")
    private Integer deletedFlag;

    @TableField(fill = FieldFill.INSERT)
    private LocalDateTime createTime;

    @TableField(fill = FieldFill.INSERT_UPDATE)
    private LocalDateTime updateTime;
}
