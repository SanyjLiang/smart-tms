package com.zeroone.star.tmsShipper.service.impl;

import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.project.dto.j5.shipper.aoyu.AssignCustomerDTO;
import com.zeroone.star.tmsShipper.entity.ShipperPrincipal;
import com.zeroone.star.tmsShipper.mapper.ayoumapper.ShipperPrincipalMapper;
import com.zeroone.star.tmsShipper.service.BaseShipperMessageServices.IShipperPrincipalService;
import lombok.extern.slf4j.Slf4j;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.util.ArrayList;
import java.util.List;

/**
 * <p>
 * 货主负责人业务实现类
 * </p>
 *
 * @author ayou
 * @since 2026-11-24
 */
@Slf4j
@Service
public class ShipperPrincipalServiceImpl extends ServiceImpl<ShipperPrincipalMapper, ShipperPrincipal> implements IShipperPrincipalService {
    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long assignCustomerService(AssignCustomerDTO dto) {
        // 1. 入参安全防线：校验非空
        if (dto == null) {
            throw new IllegalArgumentException("分配参数不能为空");
        }
        List<Long> shipperIdList = dto.getShipperIdList();
        List<Long> employeeIdList = dto.getEmployeeIdList();
        Integer principalType = dto.getPrincipalType();
        if (shipperIdList == null || shipperIdList.isEmpty()) {
            throw new IllegalArgumentException("请选择货主");
        }
        if (employeeIdList == null || employeeIdList.isEmpty()) {
            throw new IllegalArgumentException("请选择负责人");
        }
        if (principalType == null) {
            principalType = 1; // 默认客服类型 = 1
        }
        // 2. 删除已选货主原有的指定类型负责人关联 (DELETE FROM t_shipper_principal WHERE shipper_id IN (...) AND type = 1)
        LambdaQueryWrapper<ShipperPrincipal> deleteWrapper = new LambdaQueryWrapper<>();
        deleteWrapper.in(ShipperPrincipal::getShipperId, shipperIdList)
                .eq(ShipperPrincipal::getType, principalType);
        this.remove(deleteWrapper);
        // 3. 构造新的关联实体列表（双重循环将每个货主与每个客服关联）
        List<ShipperPrincipal> newPrincipalList = new ArrayList<>();
        for (Long shipperId : shipperIdList) {
            for (Long employeeId : employeeIdList) {
                ShipperPrincipal entity = new ShipperPrincipal();
                entity.setShipperId(shipperId);
                entity.setEmployeeId(employeeId);
                entity.setType(principalType);
                newPrincipalList.add(entity);
            }
        }
        // 4. 调用 IService 提供的 saveBatch 批量插入数据库
        if (!newPrincipalList.isEmpty()) {
            this.saveBatch(newPrincipalList);
        }
        log.info("成功为货主 {} 分配客服负责人 {}, 共新增关联记录 {} 条", shipperIdList, employeeIdList, newPrincipalList.size());
        return (long) shipperIdList.size();
    }
}