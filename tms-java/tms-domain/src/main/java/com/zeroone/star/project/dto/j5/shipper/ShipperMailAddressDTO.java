package com.zeroone.star.project.dto.j5.shipper;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.Size;
import lombok.Data;

/**
 * <p>
 * 描述：货主收货地址，对应 zo_tms.t_shipper_mail_address（不含 deleted_flag 与审计字段）。
 * 该表的地区信息为 code + name 双列，两级都要传，否则无法做地区级联回填。
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j5-kznf
 * @version 1.0.0
 */
@Data
@Schema(description = "货主收货地址")
public class ShipperMailAddressDTO {

    @Schema(description = "收货地址ID，新增时不传，修改时必传")
    private Long mailAddressId;

    @Schema(description = "货主ID，t_shipper_mail_address.shipper_id")
    private Long shipperId;

    @Schema(description = "收件人，t_shipper_mail_address.receive_person", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "收件人不能为空")
    @Size(max = 255, message = "收件人最多255个字符")
    private String receivePerson;

    @Schema(description = "收件人电话，t_shipper_mail_address.receive_person_phone")
    @Size(max = 255, message = "收件人电话最多255个字符")
    private String receivePersonPhone;

    // ==================== 收件地区（code + name 双列） ====================

    @Schema(description = "省份编码，t_shipper_mail_address.receive_province_code")
    private Integer receiveProvinceCode;

    @Schema(description = "省份名称，t_shipper_mail_address.receive_province_name")
    private String receiveProvinceName;

    @Schema(description = "城市编码，t_shipper_mail_address.receive_city_code")
    private Integer receiveCityCode;

    @Schema(description = "城市名称，t_shipper_mail_address.receive_city_name")
    private String receiveCityName;

    @Schema(description = "区县编码，t_shipper_mail_address.receive_district_code")
    private Integer receiveDistrictCode;

    @Schema(description = "区县名称，t_shipper_mail_address.receive_district_name")
    private String receiveDistrictName;

    @Schema(description = "详细地址，t_shipper_mail_address.receive_address")
    @Size(max = 500, message = "详细地址最多500个字符")
    private String receiveAddress;

    @Schema(description = "默认地址标识：0否 1是", example = "0")
    private Integer defaultFlag;
}
