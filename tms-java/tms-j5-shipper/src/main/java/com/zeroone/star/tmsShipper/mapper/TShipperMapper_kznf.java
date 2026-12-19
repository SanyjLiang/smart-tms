package com.zeroone.star.tmsShipper.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.zeroone.star.project.vo.j5.shipper.ShipperExportVO;
import com.zeroone.star.tmsShipper.entity.TShipper_kznf;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;

import java.util.List;

/**
 * <p>
 * 描述：货主 Mapper 接口，主表走 MyBatis-Plus，子表级联与导出连表走 XML
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j5-kznf
 * @version 1.0.0
 */
@Mapper
public interface TShipperMapper_kznf extends BaseMapper<TShipper_kznf> {

    /**
     * 导出全部货主列表（18 列，字段值已是展示文案）
     *
     * @return 导出数据集合
     */
    List<ShipperExportVO> selectExportList();

    /**
     * 级联逻辑删除货主联系人
     *
     * @param ids 货主ID集合
     * @return 影响行数
     */
    int removeContacts(@Param("ids") List<Long> ids);

    /**
     * 级联逻辑删除货主开票信息
     *
     * @param ids 货主ID集合
     * @return 影响行数
     */
    int removeInvoices(@Param("ids") List<Long> ids);

    /**
     * 级联逻辑删除货主收件地址
     *
     * @param ids 货主ID集合
     * @return 影响行数
     */
    int removeMailAddresses(@Param("ids") List<Long> ids);

    /**
     * 级联逻辑删除货主收付款方式
     *
     * @param ids 货主ID集合
     * @return 影响行数
     */
    int removePaymentWays(@Param("ids") List<Long> ids);

    /**
     * 物理清理货主业务关系，该表无 deleted_flag 字段，不清理会残留并影响唯一键
     *
     * @param ids 货主ID集合
     * @return 影响行数
     */
    int purgeShipperTypes(@Param("ids") List<Long> ids);
}