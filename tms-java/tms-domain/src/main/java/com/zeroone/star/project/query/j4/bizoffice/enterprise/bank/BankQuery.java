package com.zeroone.star.project.query.j4.bizoffice.enterprise.bank;

import com.fasterxml.jackson.annotation.JsonFormat;
import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Size;
import lombok.Data;
import lombok.EqualsAndHashCode;

import java.time.LocalDate;

/**
 * <p>
 * 描述：银行信息分页查询条件对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Jboss
 * @version 1.0.0
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "银行信息查询条件对象")
public class BankQuery extends PageQuery {

    @Schema(description = "关键字，匹配开户银行、账户名称、账号、创建人", example = "工商")
    @Size(max = 200, message = "关键字最多200个字符")
    private String keywords;

    @Schema(description = "开始时间", example = "2022-01-01")
    @JsonFormat(pattern = "yyyy-MM-dd")
    private LocalDate startTime;

    @Schema(description = "结束时间", example = "2022-12-31")
    @JsonFormat(pattern = "yyyy-MM-dd")
    private LocalDate endTime;

    @Schema(description = "企业ID，只查询该企业的银行账户；不传按当前登录企业", example = "1",
            type = "integer", format = "int64")
    private Long enterpriseId;

}
