package com.zeroone.star.tmsShipper.service.BaseShipperMessageServices;

import com.baomidou.mybatisplus.core.conditions.update.UpdateWrapper;
import com.zeroone.star.project.dto.j5.shipper.ggk.pdresultDTO;
import com.zeroone.star.project.j5.shipper.ShipperManageApis.BaseShipperMessageApis.PdResultApis;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.tmsShipper.entity.tShipper;
import com.zeroone.star.tmsShipper.mapper.ggkmapper.PdresultMapper;
import jakarta.annotation.Resource;
import org.springframework.stereotype.Service;

import java.util.ArrayList;
import java.util.List;
@Service
public class PdresultService implements PdResultApis {
    @Resource
    PdresultMapper mapper;
    @Override
    public List<JsonVO<String>> pdresultapis(List<pdresultDTO> pdresultDTOS) {
        List<JsonVO<String>>results=new ArrayList<>();
        for(pdresultDTO x:pdresultDTOS){
        tShipper state=mapper.selectById(x.getShipperId());
        if(state.getVerifyFlag()==1)results.add(JsonVO.success("已经校验，不需要重复校验"));
        Long id=x.getShipperId();
        UpdateWrapper<tShipper> uw=new UpdateWrapper<>();
        uw.eq("shipper_id",id).set("verify_flag",1);
        int r=mapper.update(uw);
        if(r==0)results.add(JsonVO.fail("校验失败"));
        results.add(JsonVO.success("校验成功"));
        }
        return results;
    }
}
