package com.zeroone.star.project.vo.j5.shipper.sgzj;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

@Data
@Schema(description = "查询邮寄信息VO")
public class GetMailAddressVO {
    @Schema(description = "邮寄地址ID")
    private Long mailAddressId;
    @Schema(description = "收件人姓名")
    private String receivePerson;
    @Schema(description = "收件人电话")
    private String receivePersonPhone;
    @Schema(description = "省份编码")
    private Integer receiveProvinceCode;
    @Schema(description = "省份名称")
    private String receiveProvinceName;
    @Schema(description = "市编码")
    private Integer receiveCityCode;
    @Schema(description = "城市名")
    private String receiveCityName;
    @Schema(description = "区县编码")
    private Integer receiveDistrictCode;
    @Schema(description = "区县名")
    private String receiveDistrictName;
    @Schema(description = "详细地址")
    private String receiveAddress;
    @Schema(description = "是否默认地址")
    private Integer defaultFlag;
}
