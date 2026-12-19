package com.zeroone.star.project.dto.j5.shipper;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

@Data
@Schema(description = "更新收件人邮箱DTO")
public class UpdateShipperEmailDTO {

    @Schema(description = "收件人邮箱ID", requiredMode = Schema.RequiredMode.REQUIRED, example = "1")
    private Long mailAddressId;

    @Schema(description = "收件人", requiredMode = Schema.RequiredMode.REQUIRED, example = "张三")
    private String receivePerson;

    @Schema(description = "收件人电话",requiredMode = Schema.RequiredMode.REQUIRED, example = "13800138000")
    private String receivePersonPhone;

    @Schema(description = "省份编码", example = "440000")
    private Integer receiveProvinceCode;

    @Schema(description = "省份名称", example = "广东省")
    private String receiveProvinceName;

    @Schema(description = "市编码", example = "440100")
    private Integer receiveCityCode;

    @Schema(description = "城市名", example = "广州市")
    private String receiveCityName;

    @Schema(description = "区县编码", example = "440106")
    private Integer receiveDistrictCode;

    @Schema(description = "区县名", example = "天河区")
    private String receiveDistrictName;

    @Schema(description = "详细地址", example = "天河路385号")
    private String receiveAddress;
}
