package com.zeroone.star.project.vo.j5.shipper.ypkb;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

@Data
@Schema(description = "邮寄地址列表项")
public class MailAddressVO {
    @Schema(description = "邮寄地址ID")
    private Long mailAddressId;
    @Schema(description = "收件人姓名")
    private String receivePerson;
    @Schema(description = "收件人手机号")
    private String receivePersonPhone;
    @Schema(description = "是否默认地址, 0否 1是", example = "0")
    private Integer defaultFlag;
    @Schema(description = "所在地区-省")
    private String receiveProvinceName;
    @Schema(description = "所在地区-市")
    private String receiveCityName;
    @Schema(description = "所在地区-区")
    private String receiveDistrictName;
    @Schema(description = "详细地址")
    private String receiveAddress;
}