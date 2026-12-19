package com.zeroone.star.project.dto.j5.shipper.ypkb;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

@Data
@Schema(description = "新增邮寄地址")
public class NewAddressAddDTO {
    @Schema(description = "货主ID", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long shipperId;
    @Schema(description = "收件人姓名")
    private String receivePerson;
    @Schema(description = "收件人手机号")
    private String receivePersonPhone;
    @Schema(description = "是否默认地址, 0否 1是", example = "0")
    private String defaultFlag;
    @Schema(description = "所在地区-省")
    private String receiveProvinceName;
    @Schema(description = "所在地区-市")
    private String receiveCityName;
    @Schema(description = "所在地区-区")
    private String receiveDistrictName;
    @Schema(description = "详细地址")
    private String receiveAddress;
}