package com.zeroone.star.tmsShipper.service.BaseShipperMessageServices;
import com.baomidou.mybatisplus.core.conditions.update.UpdateWrapper;
import com.zeroone.star.project.dto.j5.shipper.ggk.AssignTransactionDTO;
import com.zeroone.star.project.j5.shipper.ShipperManageApis.BaseShipperMessageApis.AssignTransactionApis;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.tmsShipper.entity.ggk.tshipper;
import com.zeroone.star.tmsShipper.mapper.ggkmapper.AssignTrasactionMapper;
import jakarta.annotation.Resource;
import org.springframework.stereotype.Service;

import java.util.ArrayList;
import java.util.List;
@Service
public class AssignTransactionService implements AssignTransactionApis {
    @Resource
    AssignTrasactionMapper mapper;
    @Override
    public List<JsonVO<String>> assignTransaction(List<AssignTransactionDTO> assignTransactionDTOs) {
        List<JsonVO<String>> results=new ArrayList<>();
        for(AssignTransactionDTO x:assignTransactionDTOs){
        Long id=x.getShipperId();
        UpdateWrapper<tshipper>uw=new UpdateWrapper<>();
        uw.set("manager_id",x.getManagerId()).eq("shipper_id",x.getShipperId());
        int num = mapper.update(uw);
        if(num==0){
            results.add(JsonVO.fail("失败"));
            continue;
        }
            results.add(JsonVO.success("成功"));
    }
        return results;
    }
}
