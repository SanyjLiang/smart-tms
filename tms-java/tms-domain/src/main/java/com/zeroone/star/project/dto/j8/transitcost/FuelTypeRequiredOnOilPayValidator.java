package com.zeroone.star.project.dto.j8.transitcost;

import jakarta.validation.ConstraintValidator;
import jakarta.validation.ConstraintValidatorContext;

/**
 * <p>
 * 描述：油费支出（moduleType=4）的燃料类型必填校验器
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 七洛1037
 * @version 1.0.0
 */
public class FuelTypeRequiredOnOilPayValidator
        implements ConstraintValidator<FuelTypeRequiredOnOilPay, CostAuditDTO> {

    /**
     * 油费支出模块类型值（t_car_cost_tabulation.module_type 枚举）
     */
    private static final int OIL_PAY_MODULE_TYPE = 4;

    @Override
    public boolean isValid(CostAuditDTO dto, ConstraintValidatorContext context) {
        // 入参整体为空时跳过，由字段级校验兜底
        if (dto == null) {
            return true;
        }
        // 仅油费支出（moduleType=4）要求燃料类型必填，其余类型跳过
        if (dto.getModuleType() != null && dto.getModuleType() == OIL_PAY_MODULE_TYPE) {
            return dto.getFuelType() != null;
        }
        return true;
    }
}
