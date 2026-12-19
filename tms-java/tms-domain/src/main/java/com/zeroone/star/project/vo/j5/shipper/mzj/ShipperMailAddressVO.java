package com.zeroone.star.project.vo.j5.shipper.mzj;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * <p>
 * 描述：邮寄地址, 用于编辑页回显
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author muzijiu
 * @version 1.0.0
 */

@Data
@Schema(description = "邮寄地址, 用于编辑页回显")
public class ShipperMailAddressVO {

    @Schema(description = "邮寄地址id, 编辑提交时必须回传; 不传会被当成新增")
    private Long mailAddressId;

    @Schema(description = "收件人姓名", example = "李四")
    private String receivePerson;

    @Schema(description = "收件人手机号", example = "13900139000")
    private String receivePersonPhone;

    @Schema(description = "是否默认地址：0否 1是", example = "1")
    private Integer defaultFlag;

    /* ==================== 所在地区 ==================== */

    @Schema(description = "省份编码", example = "410000")
    private Integer receiveProvinceCode;

    @Schema(description = "省份名称", example = "河南省")
    private String receiveProvinceName;

    @Schema(description = "城市编码", example = "410100")
    private Integer receiveCityCode;

    @Schema(description = "城市名称", example = "郑州市")
    private String receiveCityName;

    @Schema(description = "区县编码", example = "410102")
    private Integer receiveDistrictCode;

    @Schema(description = "区县名称", example = "金水区")
    private String receiveDistrictName;

    @Schema(description = "详细地址", example = "某某路1号")
    private String receiveAddress;

}
