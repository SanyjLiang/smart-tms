package com.zeroone.star.project.vo.j3.company;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：Company列表显示对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j3
 * @since 2026-11-21
 */
@Data
@Schema(description = "Company列表显示对象")
public class CompanyVO implements Serializable {

    private static final long serialVersionUID = 1L;

    @Schema(description = "公司ID", example = "1001")
    private Long companyId;

    @Schema(description = "公司名称", example = "中远海运集运")
    private String companyName;

    @Schema(description = "公司编号", example = "COSCO")
    private String companyCode;

    @Schema(description = "联系人", example = "王强")
    private String contact;

    @Schema(description = "联系人电话", example = "021-60001234")
    private String contactPhone;

    @Schema(description = "备注", example = "长期合作船公司")
    private String remark;

    @Schema(description = "禁用状态（0启用 1禁用）", example = "0")
    private Integer disabledFlag;

    @Schema(description = "创建人名称", example = "张明")
    private String createUserName;

    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    @Schema(description = "创建时间", example = "2026-11-20 10:00:00")
    private LocalDateTime createTime;
}
