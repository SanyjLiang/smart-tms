package com.zeroone.star.login.entity.sms;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * 短信发送记录实体，对应 t_sms_record 表。
 */
@Data
@TableName("t_sms_record")
public class SmsRecord implements Serializable {

    private static final long serialVersionUID = 1L;

    @TableId(value = "record_id", type = IdType.INPUT)
    private Long recordId;
    private Integer smsType;
    private String smsTypeDesc;
    private Integer smsSubType;
    private String smsSubTypeDesc;
    private String content;
    private String extraData;
    private String phone;
    private String serviceRecordId;
    private Integer successFlag;
    private LocalDateTime receiveTime;
    private String errorMsg;
    private LocalDateTime updateTime;
    private LocalDateTime createTime;
}
