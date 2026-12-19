package com.zeroone.star.bizoffice.mapper.costapply;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.baomidou.mybatisplus.core.metadata.IPage;
import com.zeroone.star.bizoffice.entity.costapply.OaCostApplyDO;

import com.zeroone.star.project.query.j4.bizoffice.costapply.CostApplyQuery;
import com.zeroone.star.project.vo.j4.bizoffice.costapply.CostApplyVO;
import org.apache.ibatis.annotations.Param;
import org.apache.ibatis.annotations.Select;
import org.apache.ibatis.annotations.Update;

/**
 * <p>
 * 描述：费用申请主表 Mapper 接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Seven
 * @version 1.0.0
 */

public interface OaCostApplyMapper extends BaseMapper<OaCostApplyDO> {


    /**
     * 分页查询费用申请列表（连表查部门名、人名）
     * 这个方法的具体 SQL 需要写在对应的 XML 文件里
     */
    IPage<CostApplyVO> selectCostApplyPage(IPage<CostApplyVO> page,
                                           @Param("query") CostApplyQuery query,
                                           @Param("enterpriseId") Long enterpriseId);

    /**
     * 新建费用申请主表，SQL 见 OaCostApplyMapper.xml（主键由调用方生成，create_time 取库时间）
     * @param apply 费用申请主表实体
     * @return 影响行数
     */
    int insertCostApply(OaCostApplyDO apply);

    /**
     * 审核通过 / 审核拒绝 (更新主表状态)
     * 简单的单表更新，直接用 @Update 注解搞定，不用写 XML
     */
    @Update("UPDATE t_oa_cost_apply SET status = #{status}, update_time = NOW() WHERE apply_id = #{applyId}")
    int updateCostApplyStatus(@Param("applyId") Long applyId, @Param("status") Integer status);

    /**
     * 根据部门ID查询部门名称 (用于获取费用详情)
     */
    @Select("SELECT name FROM t_department WHERE department_id = #{departmentId}")
    String selectDeptNameById(@Param("departmentId") Long departmentId);

    /**
     * 查询指定前缀下最大的费用编号，用于生成当日流水号
     * @param prefix 编号前缀，如 FYSQ20261201
     * @return 最大编号，当天没有记录时返回null
     */
    @Select("SELECT MAX(apply_no) FROM t_oa_cost_apply WHERE apply_no LIKE CONCAT(#{prefix}, '%')")
    String selectMaxApplyNo(@Param("prefix") String prefix);
}