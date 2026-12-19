package com.zeroone.star.project.dto.j5.shipper.zzh;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * @author j5-zzh
 * @version 1.0.0
 */
@Data
@Schema(description = "新增收货地址")
public class NewAddressAddDTO {
    @Schema(description = "收件人姓名")
    private String receivePerson;
    @Schema(description = "收件人手机号")
    private String receivePersonPhone;
    @Schema(description = "是否默认地址",example = "0",requiredMode = Schema.RequiredMode.REQUIRED)
    private String defaultFlag;
    @Schema(description = "所在地区")
    private String receiveAddress;
    @Schema(description = "所在地区-省")
    private String receiveProvinceName;
    @Schema(description = "所在地区-市")
    private String receiveCityName;
    @Schema(description = "所在地区-区")
    private String receiveDistrictName;
}
