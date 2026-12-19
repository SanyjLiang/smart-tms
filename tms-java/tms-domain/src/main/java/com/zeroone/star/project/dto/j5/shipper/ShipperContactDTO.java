package com.zeroone.star.project.dto.j5.shipper;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.Size;
import lombok.Data;

/**
 * <p>
 * 描述：货主联系人，对应 zo_tms.t_shipper_contact（不含 deleted_flag 与审计字段）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j5-kznf
 * @version 1.0.0
 */
@Data
@Schema(description = "货主联系人信息")
public class ShipperContactDTO {

    @Schema(description = "联系人ID，新增时不传，修改时必传")
    private Long contactId;

    @Schema(description = "货主ID，t_shipper_contact.shipper_id")
    private Long shipperId;

    @Schema(description = "联系人姓名，t_shipper_contact.contact_name", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "联系人姓名不能为空")
    @Size(max = 50, message = "联系人姓名最多50个字符")
    private String contactName;

    @Schema(description = "联系人电话，t_shipper_contact.contact_phone", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "联系人电话不能为空")
    @Size(max = 50, message = "联系人电话最多50个字符")
    private String contactPhone;

    @Schema(description = "联系人岗位，t_shipper_contact.position")
    @Size(max = 50, message = "联系人岗位最多50个字符")
    private String position;

    @Schema(description = "备注，t_shipper_contact.remark")
    @Size(max = 5000, message = "备注最多5000个字符")
    private String remark;

    // ==================== 联系人所在地区（t_shipper_contact 为 code + name 双列） ====================

    @Schema(description = "省份编码，t_shipper_contact.province_code")
    private Integer provinceCode;

    @Schema(description = "省份名称，t_shipper_contact.province_name")
    private String provinceName;

    @Schema(description = "城市编码，t_shipper_contact.city_code")
    private Integer cityCode;

    @Schema(description = "城市名称，t_shipper_contact.city_name")
    private String cityName;

    @Schema(description = "区县编码，t_shipper_contact.district_code")
    private Integer districtCode;

    @Schema(description = "区县名称，t_shipper_contact.district_name")
    private String districtName;

    @Schema(description = "详细地址，t_shipper_contact.address")
    @Size(max = 500, message = "详细地址最多500个字符")
    private String address;

    // ==================== 标识 ====================

    @Schema(description = "默认联系人标识：0否 1是", example = "0")
    private Integer defaultFlag;
}
