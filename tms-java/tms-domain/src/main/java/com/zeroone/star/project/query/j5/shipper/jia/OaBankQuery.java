package com.zeroone.star.project.query.j5.shipper.jia;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import lombok.EqualsAndHashCode;

@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "银行账户分页查询条件")
public class OaBankQuery extends PageQuery {

    @Schema(description = "关键词，匹配开户银行、账户名称或账号")
    private String keyword;
}
